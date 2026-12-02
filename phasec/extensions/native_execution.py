"""Bounded native runs with explicit input coverage for the v4 opt-in profile."""
import os
import re
import tempfile
import time

from phasec.budget import progress
from phasec.models.schemas import ExecutionResult, SingleRunExecution
from phasec.process import run_bounded
from phasec.tools.executor import _is_fatal_crash


def branch_arguments(source):
    # This known CLI is already supported by the baseline's argument inference.
    # Exercise its event branch as well as the unchanged history input. There
    # must be >=4 dynamic-schedule chunks for four workers, rather than only one.
    if all(token in source for token in ['calculate_macro_xs', 'n_nuclides',
                                         'run_event_based_simulation', 'HISTORY_BASED',
                                         'strcmp(sim_type, "event")']):
        return ['-m', 'event', '-s', 'small', '-l', '4000', '-t', '4']
    return None


def execute_native(binary_path, config, num_runs=None, omp_num_threads=None,
                   program_args=None, source_code=None, journal=None):
    start = time.monotonic()
    source = source_code or ''
    from phasec.tools import executor
    selected = program_args if program_args is not None else config.detector.program_args
    args = list(selected) if selected is not None else executor.infer_program_cli_args(source)
    original_args = list(args)
    scenarios = [args]
    if (selected is None and config.source_context.explore_cli_branches
            and config.detector.workload_profile == 'standard'):
        extra = branch_arguments(source)
        if extra is not None and extra not in scenarios:
            # The event case has 4,000 lookups; the unchanged default history
            # case has 300,000 particles * 100 lookups. Try the cheaper case
            # first. A positive race already suffices; NO_RACE still requires
            # every scenario to complete. Never choose by an oracle label.
            scenarios.insert(0, extra)
    env = os.environ.copy()
    env['OMP_TOOL_LIBRARIES'] = config.compiler.drace_lib_path
    env['OMP_NUM_THREADS'] = str(omp_num_threads or config.detector.default_omp_num_threads)
    runs = []
    for args in scenarios:
        if journal is not None:
            journal.append(dict(kind='native_input', program_args=args,
                                additional_input=args != original_args))
        for sample in range(num_runs or config.detector.runs_per_attempt):
            env.pop('CIVA_EXPLORE_PTHREAD_SCHEDULE', None)
            if (sample > 0 and config.source_context.explore_pthread_schedules
                    and re.search(r'\bpthread_create\s*\(',source)
                    and not re.search(r'#\s*pragma\s+omp\b',source)):
                child_delay = sample % 2 == 0
                env['CIVA_EXPLORE_PTHREAD_SCHEDULE'] = 'child' if child_delay else '1'
                if journal is not None:
                    journal.append(dict(kind='pthread_schedule', sample=sample+1,
                                        variant='worker_delay_before_start' if child_delay else 'creator_delay_after_create',
                                        delay_us=10000 if child_delay else 1000))
            progress('native execution', program_args=args, sample=len(runs)+1)
            began = time.monotonic()
            with tempfile.TemporaryDirectory(prefix='civa_native_v4_') as cwd:
                result = run_bounded([os.path.abspath(binary_path), *args],
                                     timeout=config.detector.execution_timeout_sec,
                                     max_output_bytes=config.detector.max_output_bytes, cwd=cwd, env=env)
            crashed = _is_fatal_crash(result.returncode, result.stdout, result.stderr,
                                      config.detector.race_exit_code) and not result.timed_out
            error = ('\nNative execution timed out.' if result.timed_out else
                     '\nNative output limit exceeded.' if result.output_limited else '')
            runs.append(SingleRunExecution(run_index=len(runs)+1, return_code=result.returncode,
                stdout=result.stdout, stderr=result.stderr+error, timed_out=result.timed_out,
                crashed=crashed, output_limited=result.output_limited,
                signal_num=-result.returncode if result.returncode < 0 else None,
                duration_sec=round(time.monotonic()-began, 4), program_args=args))
            if result.returncode == config.detector.race_exit_code or crashed or result.timed_out:
                break
        if runs[-1].return_code == config.detector.race_exit_code or runs[-1].crashed or runs[-1].timed_out:
            break
    return ExecutionResult(runs=runs, any_timed_out=any(r.timed_out for r in runs),
                           any_crashed=any(r.crashed for r in runs),
                           total_duration_sec=round(time.monotonic()-start, 4))
