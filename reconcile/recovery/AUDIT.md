# Run failure audit

Distinct run results: 789
Files/archive members inspected: 13191

Latest result is selected by timestamp within each evaluation mode; no best-verdict selection.

| Program | Mode | Verdict | Cause | Source bytes |
|---|---|---|---|---:|
| DRB042 | blind_evaluation | VALIDATION_ERROR | instrumentation_validation | 274193 |
| P111 | blind_evaluation | TIMEOUT | timeout | 3611 |
| P130 | blind_evaluation | COMPILE_ERROR | unsupported_openmp | 881 |
| P138 | blind_evaluation | VALIDATION_ERROR | instrumentation_validation | 187301 |
| P172 | blind_evaluation | VALIDATION_ERROR | instrumentation_validation | 174713 |
| P175 | blind_evaluation | COMPILE_ERROR | compile_error | 18770 |
| P196 | blind_evaluation | RUNTIME_ERROR | segfault_requires_replay | 3876 |
| P205 | blind_evaluation | COMPILE_ERROR | unsupported_openmp | 439 |
| P21 | blind_evaluation | TIMEOUT | timeout | 37653 |
| P293 | blind_evaluation | RUNTIME_ERROR | segfault_requires_replay | 845 |
| P309 | blind_evaluation | RUNTIME_ERROR | segfault_requires_replay | 481 |
| P316 | blind_evaluation | RUNTIME_ERROR | segfault_requires_replay | 611 |
| P318 | blind_evaluation | COMPILE_ERROR | unsupported_openmp | 5995 |
| P333 | blind_evaluation | RUNTIME_ERROR | segfault_requires_replay | 848 |
| P334 | blind_evaluation | RUNTIME_ERROR | segfault_requires_replay | 638 |
| P356 | blind_evaluation | RUNTIME_ERROR | segfault_requires_replay | 805 |
| P395 | blind_evaluation | VALIDATION_ERROR | instrumentation_validation | 882 |
| P404 | blind_evaluation | RUNTIME_ERROR | segfault_requires_replay | 351 |
| P423 | blind_evaluation | RUNTIME_ERROR | segfault_requires_replay | 361 |
| P426 | blind_evaluation | RUNTIME_ERROR | segfault_requires_replay | 4342 |
| P83 | blind_evaluation | COMPILE_ERROR | compile_error | 328 |

Retry manifest contains only inconclusive blind results with an unambiguous local source.
Original runs remain unchanged. Source/semantic validation and fresh execution are required
before updating any result. These repairs do not establish superiority over Archer.

Programs with no completed result: P310
