"""Isolated benchmark workers; aggregate files are written only by the parent."""
from __future__ import annotations

import multiprocessing
import os
import queue
import signal
import time
from collections import deque
from contextlib import contextmanager

from phasec.models.schemas import GroundTruthLabel, ManifestProgramEntry, PipelineConfig


@contextmanager
def experiment_lock(directory):
    import fcntl
    directory.mkdir(parents=True, exist_ok=True)
    with (directory / "run.lock").open("a+") as stream:
        try:
            fcntl.flock(stream, fcntl.LOCK_EX | fcntl.LOCK_NB)
        except BlockingIOError:
            raise ValueError("This experiment already has an active runner. Stop it before resuming the same experiment.") from None
        stream.seek(0)
        stream.truncate()
        stream.write(str(os.getpid())+"\n")
        stream.flush()
        try:
            yield
        finally:
            fcntl.flock(stream, fcntl.LOCK_UN)


def _worker(config_data, tasks, events, factory):
    signal.signal(signal.SIGINT, signal.SIG_IGN)
    def stop(signum, frame):
        raise KeyboardInterrupt
    signal.signal(signal.SIGTERM, stop)
    try:
        from phasec.extensions.controller import ReportingController as PhaseCPipelineController
        config = PipelineConfig.model_validate(config_data)
        controller = factory(config) if factory else PhaseCPipelineController(config)
        while True:
            job = tasks.get()
            if job is None:
                return
            index, entry_data, experiment_id, artifacts_dir = job
            entry = ManifestProgramEntry.model_validate(entry_data)
            gt = GroundTruthLabel.model_validate(entry_data) if entry.expected_verdict is not None else None
            result = controller.run_program(
                source_path=entry.source_path,program_id=entry.program_id,experiment_id=experiment_id,
                ground_truth=gt,artifacts_dir=artifacts_dir,tags=entry.tags,
                attempt_callback=lambda attempt:events.put(("attempt",attempt.model_dump_json())),
                progress_callback=lambda event:events.put(("progress",event)),
                **({"program_args":entry.program_args} if entry.program_args is not None else {}))
            events.put(("result",(index,result.model_dump_json())))
    except KeyboardInterrupt:
        pass  # Controller/native finally blocks clean up the current program.
    except BaseException as exc:
        events.put(("worker_error",f"{type(exc).__name__}: {exc}"))


def parallel_events(entries, config, experiment_id, artifacts_dir, workers, factory=None):
    """Yield progress/attempt/result events; schedule at most one job per worker.

    spawn gives each worker its own main thread, ADK event loop and SIGALRM.
    The reporting adapter tracks native children for cancellation cleanup.
    """
    context = multiprocessing.get_context("spawn")
    tasks, events = context.Queue(), context.Queue()
    pending = deque(entries)
    processes = []
    active = 0
    try:
        for _ in range(min(workers,len(entries))):
            process = context.Process(target=_worker,args=(config.model_dump(mode="json"),tasks,events,factory))
            process.start()
            processes.append(process)
        for _ in processes:
            index,entry = pending.popleft()
            tasks.put((index,entry.model_dump(mode="json"),experiment_id,str(artifacts_dir)))
            active += 1
            yield "started",entry.program_id
        while active:
            try:
                kind,payload = events.get(timeout=0.2)
            except queue.Empty:
                dead = [p for p in processes if p.exitcode is not None]
                if dead:
                    raise RuntimeError(f"Benchmark worker exited before completing its assigned jobs: {[p.exitcode for p in dead]}")
                continue
            if kind == "worker_error":
                raise RuntimeError(payload)
            yield kind,payload
            if kind == "result":
                active -= 1
                if pending:
                    index,entry = pending.popleft()
                    tasks.put((index,entry.model_dump(mode="json"),experiment_id,str(artifacts_dir)))
                    active += 1
                    yield "started",entry.program_id
        for _ in processes:
            tasks.put(None)
        for process in processes:
            process.join(timeout=10)
    finally:
        # Closing the generator on Ctrl+C terminates workers via Python's signal
        # handler, so the reporting adapter cleans up owned native children.
        for process in processes:
            if process.is_alive():
                process.terminate()
        deadline = time.monotonic()+10
        for process in processes:
            process.join(timeout=max(0,deadline-time.monotonic()))
            if process.is_alive():
                process.kill()
                process.join()
        for channel in (tasks,events):
            channel.cancel_join_thread()
            channel.close()
