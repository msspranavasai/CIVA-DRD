"""Pydantic data models and schemas for the Phase C Multi-Agent Pipeline."""

from __future__ import annotations

from enum import Enum
from typing import Any, Dict, List, Optional, Literal
from pydantic import BaseModel, Field


class EvaluationMode(str, Enum):
    BLIND = "blind_evaluation"
    ORACLE_GUIDED = "oracle_guided"


class ConcurrencyModel(str, Enum):
    OPENMP = "openmp"
    PTHREADS = "pthreads"
    HYBRID = "hybrid"
    SERIAL = "serial"


class RaceVerdict(str, Enum):
    RACE = "RACE"
    NO_RACE = "NO_RACE"
    COMPILE_ERROR = "COMPILE_ERROR"
    RUNTIME_ERROR = "RUNTIME_ERROR"
    TIMEOUT = "TIMEOUT"
    VALIDATION_ERROR = "VALIDATION_ERROR"
    AGENT_ERROR = "AGENT_ERROR"
    UNKNOWN_OUTPUT = "UNKNOWN_OUTPUT"

    @property
    def is_conclusive(self) -> bool:
        return self in (RaceVerdict.RACE, RaceVerdict.NO_RACE)


class RepairTriggerReason(str, Enum):
    COMPILE_ERROR = "compile_error"
    VALIDATION_ERROR = "validation_error"
    RUNTIME_ERROR = "runtime_error"
    TIMEOUT = "timeout"
    ORACLE_DISCREPANCY = "oracle_discrepancy"


class ParallelRegionSpan(BaseModel):
    construct_type: str = Field(..., description="e.g., omp_parallel, omp_for, omp_task, pthread_worker, main")
    start_line: int
    end_line: int
    phase_ids: List[int] = Field(default_factory=list)
    function_name: Optional[str] = None
    clauses: List[str] = Field(default_factory=list)


class MemoryAccessCandidate(BaseModel):
    variable: str
    expression: str
    access_type: str = Field(..., description="read, write, atomic_read, atomic_write")
    line_number: int
    phase_id: int
    in_atomic_region: bool = False
    in_critical_or_lock: bool = False
    is_shared_candidate: bool = True
    function_name: Optional[str] = None


class ProgramContextReport(BaseModel):
    program_id: str
    concurrency_model: ConcurrencyModel
    detected_headers: List[str] = Field(default_factory=list)
    thread_id_expression: str = Field(
        default="drace_tid()",
        description="Recommended thread ID expression: omp_get_thread_num() for pure OpenMP, drace_tid() for Pthreads/tasks",
    )
    phase_ids_present: List[int] = Field(default_factory=list)
    line_to_phase_map: Dict[int, int] = Field(default_factory=dict)
    parallel_regions: List[ParallelRegionSpan] = Field(default_factory=list)
    synchronization_constructs: List[str] = Field(default_factory=list)
    shared_variables: List[str] = Field(default_factory=list)
    private_variables: List[str] = Field(default_factory=list)
    line_private_variables: Dict[int, List[str]] = Field(default_factory=dict, exclude=True)
    candidate_accesses: List[MemoryAccessCandidate] = Field(default_factory=list)
    instrumentation_notes: List[str] = Field(default_factory=list)


class InstrumentationOutput(BaseModel):
    instrumented_source: str
    inserted_calls_count: int = 0
    rationale: str = ""
    used_fallback: bool = False
    agent_model: str = ""


class ReviewFinding(BaseModel):
    severity: str = Field(..., description="error, warning, info")
    category: str = Field(
        ...,
        description="api_signature, phase_id, thread_id, syntax, semantics, coverage, header",
    )
    line_number: Optional[int] = None
    message: str


class ReviewReport(BaseModel):
    approved: bool
    incomplete: bool = Field(default=False, exclude=True)
    used_fallback: bool = Field(default=False, exclude=True)
    agent_error: Optional[str] = Field(default=None, exclude=True)
    findings: List[ReviewFinding] = Field(default_factory=list)
    summary: str = ""
    suggested_fixes: List[str] = Field(default_factory=list)


class RepairOutput(BaseModel):
    repaired_source: str
    trigger_reason: RepairTriggerReason
    root_cause_diagnosis: str = ""
    changes_made: List[str] = Field(default_factory=list)
    used_fallback: bool = False


class ValidationCategoryResult(BaseModel):
    category: str
    passed: bool
    errors: List[str] = Field(default_factory=list)
    warnings: List[str] = Field(default_factory=list)
    metadata: Dict[str, Any] = Field(default_factory=dict)


class ValidationReport(BaseModel):
    passed: bool
    categories: Dict[str, ValidationCategoryResult] = Field(default_factory=dict)
    all_errors: List[str] = Field(default_factory=list)
    all_warnings: List[str] = Field(default_factory=list)


class CompileResult(BaseModel):
    succeeded: bool
    command: List[str] = Field(default_factory=list)
    return_code: int = -1
    stdout: str = ""
    stderr: str = ""
    binary_path: Optional[str] = None
    duration_sec: float = 0.0
    timed_out: bool = False


class SingleRunExecution(BaseModel):
    run_index: int
    return_code: int
    stdout: str = ""
    stderr: str = ""
    timed_out: bool = False
    crashed: bool = False
    signal_num: Optional[int] = None
    duration_sec: float = 0.0
    output_limited: bool = False
    program_args: List[str] = Field(default_factory=list)


class ExecutionResult(BaseModel):
    runs: List[SingleRunExecution] = Field(default_factory=list)
    any_timed_out: bool = False
    any_crashed: bool = False
    total_duration_sec: float = 0.0


class DetectedRaceEvent(BaseModel):
    phase_id: int
    line1: int
    line2: int
    raw_message: str
    source_path: Optional[str] = None
    original_line1: Optional[int] = None
    original_line2: Optional[int] = None
    original_lines1: List[int] = Field(default_factory=list)
    original_lines2: List[int] = Field(default_factory=list)
    source_snippet1: str = ""
    source_snippet2: str = ""
    location_status: str = "phase_b_only"


class DetectorResult(BaseModel):
    verdict: RaceVerdict
    races_detected: List[DetectedRaceEvent] = Field(default_factory=list)
    raw_stdout: str = ""
    raw_stderr: str = ""
    exit_codes: List[int] = Field(default_factory=list)
    error_reason: Optional[str] = None


class GroundTruthLabel(BaseModel):
    expected_verdict: RaceVerdict
    expected_phase: Optional[int] = None
    expected_lines: List[int] = Field(default_factory=list)
    race_location_text: Optional[str] = None
    what_changed: Optional[str] = None
    benchmark_suite: Optional[str] = None


class GroundTruthComparison(BaseModel):
    has_ground_truth: bool = False
    expected_verdict: Optional[RaceVerdict] = None
    predicted_verdict: RaceVerdict
    verdict_matches: Optional[bool] = None
    expected_phase: Optional[int] = None
    detected_phases: List[int] = Field(default_factory=list)
    phase_matches: Optional[bool] = None
    classification: Optional[str] = Field(
        default=None,
        description="TP, TN, FP, FN, or INCONCLUSIVE",
    )
    discrepancy_feedback: Optional[str] = None


class AttemptRecord(BaseModel):
    experiment_id: str
    program_id: str
    attempt_number: int
    evaluation_mode: EvaluationMode
    trigger_reason: Optional[RepairTriggerReason] = None
    instrumented_source_hash: str
    instrumented_source_path: Optional[str] = None
    review_report: Optional[ReviewReport] = None
    validation_report: Optional[ValidationReport] = None
    compile_result: Optional[CompileResult] = None
    execution_result: Optional[ExecutionResult] = None
    detector_result: Optional[DetectorResult] = None
    ground_truth_comparison: Optional[GroundTruthComparison] = None
    verdict: RaceVerdict
    duration_sec: float = 0.0


class ProgramExperimentResult(BaseModel):
    experiment_id: str
    program_id: str
    source_path: str
    concurrency_model: ConcurrencyModel
    evaluation_mode: EvaluationMode
    model_name: str
    prompt_version: str
    phase_a_executed: bool = False
    phase_b_source_path: Optional[str] = None
    source_map_path: Optional[str] = None
    final_instrumented_source_path: Optional[str] = None
    first_attempt_verdict: RaceVerdict
    final_verdict: RaceVerdict
    total_attempts: int
    repair_attempts_used: int = 0
    compile_succeeded: bool = False
    validation_passed: bool = False
    runtime_succeeded: bool = False
    races_detected: List[DetectedRaceEvent] = Field(default_factory=list)
    ground_truth: Optional[GroundTruthLabel] = None
    first_attempt_comparison: Optional[GroundTruthComparison] = None
    final_comparison: Optional[GroundTruthComparison] = None
    attempts: List[AttemptRecord] = Field(default_factory=list)
    total_duration_sec: float = 0.0
    timestamp_utc: str = ""
    tags: List[str] = Field(default_factory=list)
    agent_error: Optional[str] = None


class ManifestProgramEntry(BaseModel):
    program_id: str
    source_path: str
    phase_b_source_path: Optional[str] = None
    concurrency_model: Optional[ConcurrencyModel] = None
    expected_verdict: Optional[RaceVerdict] = None
    expected_phase: Optional[int] = None
    expected_lines: List[int] = Field(default_factory=list)
    race_location_text: Optional[str] = None
    what_changed: Optional[str] = None
    benchmark_suite: Optional[str] = None
    tags: List[str] = Field(default_factory=list)
    program_args: Optional[List[str]] = None


class BatchManifest(BaseModel):
    manifest_id: str
    description: str = ""
    programs: List[ManifestProgramEntry] = Field(default_factory=list)


class DenominatorMetrics(BaseModel):
    denominator_name: str = Field(..., description="all_programs or executable_programs")
    total_count: int = 0
    labeled_count: int = 0
    tp: int = 0
    tn: int = 0
    fp: int = 0
    fn: int = 0
    inconclusive: int = 0
    accuracy: float = 0.0
    precision: float = 0.0
    recall: float = 0.0
    f1_score: float = 0.0


class ExperimentSummary(BaseModel):
    experiment_id: str
    evaluation_mode: EvaluationMode
    model_name: str
    prompt_version: str
    total_programs: int = 0
    openmp_programs: int = 0
    pthreads_programs: int = 0
    first_attempt_compile_success_count: int = 0
    first_attempt_compile_success_rate: float = 0.0
    final_compile_success_count: int = 0
    final_compile_success_rate: float = 0.0
    validation_pass_count: int = 0
    validation_pass_rate: float = 0.0
    runtime_success_count: int = 0
    runtime_success_rate: float = 0.0
    timeout_count: int = 0
    timeout_rate: float = 0.0
    average_attempts: float = 0.0
    average_repairs: float = 0.0
    first_attempt_all_programs_metrics: DenominatorMetrics
    first_attempt_executable_metrics: DenominatorMetrics
    final_all_programs_metrics: DenominatorMetrics
    final_executable_metrics: DenominatorMetrics
    generated_at_utc: str = ""


class ModelConfig(BaseModel):
    provider: str = "google_adk"
    model_name: str = "gemini-4-argon"
    temperature: float = 0.0
    allow_deterministic_fallback: bool = False
    prompt_version: str = "v1.0"
    request_timeout_sec: float = Field(default=180.0, gt=0)
    max_llm_calls: int = Field(default=12, ge=1)
    transient_request_retries: int = Field(default=0, ge=0, le=3)


class SourceContextConfig(BaseModel):
    enabled: bool = False
    compiler_private_scopes: bool = False
    deterministic_read_repairs: bool = False
    native_compatibility: bool = False
    task_barrier_joins: bool = False
    explore_cli_branches: bool = False
    intern_shadow_states: bool = False
    explore_pthread_schedules: bool = False
    batch_memory_events: bool = False
    normalize_assignment_candidates: bool = False
    context_llm_budget_sec: float = Field(default=90.0, gt=0, allow_inf_nan=False)
    # Character budgets are conservative, tokenizer-independent bounds.
    inline_max_chars: int = Field(default=24000, ge=1000)
    chunk_max_chars: int = Field(default=10000, ge=500)
    overlap_lines: int = Field(default=8, ge=0, le=50)
    retrieval_max_chars: int = Field(default=4000, ge=0)
    embedding_model: Optional[str] = None
    cache_dir: str = "runs/.source_index"
    cache_completions: bool = True


class CompilerConfig(BaseModel):
    c_compiler: str = "/opt/homebrew/opt/llvm/bin/clang"
    cxx_compiler: str = "/opt/homebrew/opt/llvm/bin/clang++"
    clang_format: str = "/opt/homebrew/opt/llvm/bin/clang-format"
    omp_include_dir: str = "/opt/homebrew/opt/llvm/lib/clang/22/include"
    omp_lib_dir: str = "/opt/homebrew/opt/llvm/lib"
    drace_include_dir: str = "runtime/drace/src"
    drace_lib_path: str = "runtime/drace/build/libdrace.so"
    pri_lib_path: str = "runtime/pri/build/pri.so"
    phase_a_compile_timeout_sec: float = Field(default=120,gt=0)
    extra_cflags: List[str] = Field(default_factory=lambda: ["-g", "-O0", "-fopenmp"])
    extra_ldflags: List[str] = Field(default_factory=lambda: ["-lpthread"])


class DetectorConfig(BaseModel):
    workload_profile: Literal["standard", "bounded"] = "standard"
    runs_per_attempt: int = 2
    execution_timeout_sec: float = Field(default=10.0, gt=0, allow_inf_nan=False)
    compilation_timeout_sec: float = 15.0
    default_omp_num_threads: int = 4
    race_exit_code: int = 80
    max_output_bytes: int = Field(default=1048576, ge=1024)
    program_args: Optional[List[str]] = None


class RetryPolicyConfig(BaseModel):
    max_total_attempts: int = 4
    max_compile_repairs: int = 2
    max_validation_repairs: int = 2
    max_runtime_repairs: int = 2
    repair_timeouts_with_agent: bool = False
    max_oracle_refinements: int = 2
    stop_on_repeated_identical_source: bool = True


class PhaseBConfig(BaseModel):
    auto_run_phase_a_if_unaugmented: bool = True
    clean_comments: bool = True
    preserve_phase_id_comments: bool = True
    format_with_braces: bool = True
    trim_blank_lines: bool = False
    trim_trailing_whitespace: bool = False
    partial_join_groups: bool = False


class StorageConfig(BaseModel):
    runs_root_dir: str = "runs"
    save_intermediate_binaries: bool = False


class FixesConfig(BaseModel):
    """Opt-in corrections (docs/RELIABILITY_FIXES.md). All off by default."""
    # Validator and Phase B correctness
    member_access_coverage: bool = False       # `&a.counter` covers the candidate `counter`
    unannotated_phase_one: bool = False        # prompt rule: phase 1 for unannotated OpenMP lines
    callid_feedback: bool = False              # name the wrong callID (line) argument in feedback
    worksharing_barrier_at_end: bool = False   # implicit barrier of single/for/sections at body end
    # Agent and budget handling
    record_agent_errors: bool = False          # keep the exception text when an agent fails
    min_request_sec: float = Field(default=0.0, ge=0)  # do not send an LLM request with less time left
    context_budget_per_window_sec: float = Field(default=0.0, ge=0)  # added to the context budget per window
    # Methodology changes: decide before enabling
    agent_failure_retries: int = Field(default=0, ge=0)  # re-run a failed agent call, counted in tags
    window_fallback: bool = False              # a failed window keeps the deterministic accesses
    # Reporting and portability
    location_mapping_v2: bool = False          # map lines through split literals and deduplicated includes
    darwin_pthread_barrier: bool = False       # pthread_barrier_t shim when compiling on macOS
    linux_dwarf_aranges: bool = False          # clang on Linux: emit .debug_aranges so pri.so can resolve lines


class PipelineConfig(BaseModel):
    baseline_commit: str = "16e3ae8517ea2b39553765987c834032db9e0fdc"
    pipeline_revision: str = "native-teardown-v1"
    batch_workers: int = Field(default=1, ge=1)
    program_timeout_sec: Optional[float] = Field(default=None, gt=0, allow_inf_nan=False)
    evaluation_mode: EvaluationMode = EvaluationMode.BLIND
    model: ModelConfig = Field(default_factory=ModelConfig)
    source_context: SourceContextConfig = Field(default_factory=SourceContextConfig)
    compiler: CompilerConfig = Field(default_factory=CompilerConfig)
    detector: DetectorConfig = Field(default_factory=DetectorConfig)
    retry_policy: RetryPolicyConfig = Field(default_factory=RetryPolicyConfig)
    phase_b: PhaseBConfig = Field(default_factory=PhaseBConfig)
    storage: StorageConfig = Field(default_factory=StorageConfig)
    fixes: FixesConfig = Field(default_factory=FixesConfig)

