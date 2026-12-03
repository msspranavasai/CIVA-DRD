"""Pydantic data models and schemas for the Phase C Multi-Agent Pipeline."""

from __future__ import annotations

from enum import Enum
from typing import Any, Dict, List, Optional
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


class CompilerConfig(BaseModel):
    c_compiler: str = "/opt/homebrew/opt/llvm/bin/clang"
    cxx_compiler: str = "/opt/homebrew/opt/llvm/bin/clang++"
    clang_format: str = "/opt/homebrew/opt/llvm/bin/clang-format"
    omp_include_dir: str = "/opt/homebrew/opt/llvm/lib/clang/22/include"
    omp_lib_dir: str = "/opt/homebrew/opt/llvm/lib"
    drace_include_dir: str = "runtime/drace/src"
    drace_lib_path: str = "runtime/drace/build/libdrace.so"
    pri_lib_path: str = "runtime/pri/build/pri.so"
    extra_cflags: List[str] = Field(default_factory=lambda: ["-g", "-O0", "-fopenmp"])
    extra_ldflags: List[str] = Field(default_factory=lambda: ["-lpthread"])


class DetectorConfig(BaseModel):
    runs_per_attempt: int = 2
    execution_timeout_sec: float = 10.0
    compilation_timeout_sec: float = 15.0
    default_omp_num_threads: int = 4
    race_exit_code: int = 80


class RetryPolicyConfig(BaseModel):
    max_total_attempts: int = 4
    max_compile_repairs: int = 2
    max_validation_repairs: int = 2
    max_runtime_repairs: int = 2
    max_oracle_refinements: int = 2
    stop_on_repeated_identical_source: bool = True


class PhaseBConfig(BaseModel):
    auto_run_phase_a_if_unaugmented: bool = True
    clean_comments: bool = True
    preserve_phase_id_comments: bool = True
    format_with_braces: bool = True


class StorageConfig(BaseModel):
    runs_root_dir: str = "runs"
    save_intermediate_binaries: bool = False


class PipelineConfig(BaseModel):
    evaluation_mode: EvaluationMode = EvaluationMode.BLIND
    model: ModelConfig = Field(default_factory=ModelConfig)
    compiler: CompilerConfig = Field(default_factory=CompilerConfig)
    detector: DetectorConfig = Field(default_factory=DetectorConfig)
    retry_policy: RetryPolicyConfig = Field(default_factory=RetryPolicyConfig)
    phase_b: PhaseBConfig = Field(default_factory=PhaseBConfig)
    storage: StorageConfig = Field(default_factory=StorageConfig)

