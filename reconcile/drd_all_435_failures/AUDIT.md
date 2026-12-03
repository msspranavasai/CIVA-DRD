# Run failure audit

Distinct run results: 435
Files/archive members inspected: 7187

Latest result is selected by timestamp within each evaluation mode; no best-verdict selection.

| Program | Mode | Verdict | Cause | Source bytes |
|---|---|---|---|---:|
| P111 | blind_evaluation | TIMEOUT | timeout | 3611 |
| P129 | blind_evaluation | COMPILE_ERROR | unsupported_openmp | 502 |
| P130 | blind_evaluation | COMPILE_ERROR | unsupported_openmp | 881 |
| P138 | blind_evaluation | VALIDATION_ERROR | instrumentation_validation | 187301 |
| P152 | blind_evaluation | TIMEOUT | timeout | 1059 |
| P172 | blind_evaluation | VALIDATION_ERROR | instrumentation_validation | 174713 |
| P175 | blind_evaluation | TIMEOUT | timeout | 18770 |
| P196 | blind_evaluation | RUNTIME_ERROR | segfault_requires_replay | 3876 |
| P205 | blind_evaluation | COMPILE_ERROR | unsupported_openmp | 439 |
| P21 | blind_evaluation | TIMEOUT | timeout | 37653 |
| P272 | blind_evaluation | RUNTIME_ERROR | segfault_requires_replay | 738 |
| P276 | blind_evaluation | VALIDATION_ERROR | instrumentation_validation | 5854 |
| P288 | blind_evaluation | VALIDATION_ERROR | instrumentation_validation | 5597 |
| P293 | blind_evaluation | RUNTIME_ERROR | segfault_requires_replay | 845 |
| P309 | blind_evaluation | RUNTIME_ERROR | segfault_requires_replay | 481 |
| P310 | blind_evaluation | COMPILE_ERROR | compile_error | 5808 |
| P316 | blind_evaluation | RUNTIME_ERROR | segfault_requires_replay | 611 |
| P318 | blind_evaluation | COMPILE_ERROR | unsupported_openmp | 5995 |
| P333 | blind_evaluation | VALIDATION_ERROR | instrumentation_validation | 848 |
| P334 | blind_evaluation | RUNTIME_ERROR | segfault_requires_replay | 638 |
| P356 | blind_evaluation | RUNTIME_ERROR | segfault_requires_replay | 805 |
| P395 | blind_evaluation | RUNTIME_ERROR | segfault_requires_replay | 882 |
| P404 | blind_evaluation | RUNTIME_ERROR | segfault_requires_replay | 351 |
| P423 | blind_evaluation | RUNTIME_ERROR | segfault_requires_replay | 361 |
| P426 | blind_evaluation | COMPILE_ERROR | platform_compatibility | 4342 |
| P55 | blind_evaluation | TIMEOUT | timeout | 1415 |
| P57 | blind_evaluation | VALIDATION_ERROR | instrumentation_validation | 29615 |
| P62 | blind_evaluation | VALIDATION_ERROR | instrumentation_validation | 88039 |
| P73 | blind_evaluation | COMPILE_ERROR | compile_error | 168555 |
| P83 | blind_evaluation | COMPILE_ERROR | compile_error | 328 |
| P84 | blind_evaluation | COMPILE_ERROR | unsupported_openmp | 628 |

Retry manifest contains only inconclusive blind results with an unambiguous local source.
Original runs remain unchanged. Source/semantic validation and fresh execution are required
before updating any result. These repairs do not establish superiority over Archer.

Programs with no completed result: 
