# v0.37.0 shared-trace comparison pilot

Prioritize the user's request for a common data comparison. This is NOT formal L3 or HF-Score. One GitHub runner, sequential processes, 8192 requested slots, loads 70/85/95%, seeds 101/102/103, 16 cycles, each deleting then inserting floor(5% of live keys), 128 hits and 128 misses/cycle. The same serialized initial keys and operations are replayed; static uses same initial set and deterministic 4096 hits/misses per trace, checked query fingerprint. Variant order randomized deterministically within each case. 108 dynamic attempts and 126 static attempts. Pinned unchanged author ZombieHT (four variants) and TPHT (two variants), classic controls, Basic Bubble-up diagnostic deletion extension, Appendix C finite parameters unchanged from previous experiment, Advanced/Appendix B static only with prior parameters. Exact key-set semantics, no comparable 64-bit payload or allocator accounting, physical capacities may differ. Timing via per-operation steady clock includes timer overhead; median of complete seeds only, never rank incomplete cohorts as equivalent. Memory is implementation-reported or process peak RSS (includes harness), not allocator-equivalent. Std set memory unmeasured. All failed processes, logs and trace files retained. Partner Hashing currently conditional fixed-size implementation cannot replay arbitrary multi-delete batch traces; DMPP06 and Siegel are dependencies not complete comparable hash tables. Separate full/single-hole trace track required for Partner. No algorithm changes. Formal frozen platform still unbound.

CI incident v0.35.0 Alg4/5 run 46389588810: all 27 CTests, ASan/UBSan and 60 observations passed, artifact uploaded; non-fast-forward main push failed due concurrent archival. Remove historical evidence writeback for this workflow; preserve artifacts without replacing old version files. Current benchmark uses isolated archival branch.


## Verified results

[Independent cloud run 46391697883](https://github.com/ZJY-HSBL/HashFrontier/actions/runs/46391697883): 234 attempts, 231 complete (105/108 dynamic, 126/126 static). Three dynamic Basic Bubble-up runs at 95% load hit the core eviction limit; all failures preserved. All complete cases passed membership checks and matching trace fingerprints. Nine binary traces, 8192 requested slots, 70/85/95% load, seeds 101–103, 16 churn cycles. One Intel Xeon 6975P-C GitHub runner, GCC 13.3, not frozen formal host.

## 95% dynamic load (median across complete seeds, ns/op)

| Algorithm | Completed | Hit ns | Miss ns | Insert ns | Delete ns | Update P99 ns | Reported bytes |
|---|---:|---:|---:|---:|---:|---:|---:|
| std_unordered_set | 3/3 | 48.644 | 51.252 | 59.658 | 68.022 | 99.0 | — |
| linear_tombstone | 3/3 | 58.279 | 1474.61 | 1300.422 | 60.445 | 5664.0 | 131072.0 |
| linear_backshift | 3/3 | 44.508 | 130.982 | 90.799 | 327.934 | 1347.0 | 131072.0 |
| robin_hood | 3/3 | 53.311 | 58.58 | 404.431 | 187.284 | 1835.0 | 131072.0 |
| tpht_flatten | 3/3 | 43.73 | 38.045 | 44.88 | 46.209 | 86.0 | 134785.0 |
| tpht_chained | 3/3 | 55.75 | 50.905 | 67.88 | 73.702 | 117.0 | 87092.0 |
| bubble_up_basic | 0/3 | — | — | — | — | — | — |
| bubble_appendix_c | 3/3 | 54.636 | 55.336 | 4266.485 | 54.931 | 7523.0 | 131072.0 |
| zombie_RHM | 3/3 | 53.818 | 48.585 | 692.905 | 827.447 | 5438.0 | 126311.0 |
| zombie_TRHM | 3/3 | 64.131 | 55.458 | 257.4 | 72.475 | 1350.0 | 127455.0 |
| zombie_GZHM | 3/3 | 61.738 | 53.235 | 654.623 | 69.183 | 2915.0 | 127455.0 |
| zombie_GZHM_ADAPTIVE | 3/3 | 62.043 | 54.034 | 548.421 | 68.813 | 2415.0 | 127455.0 |

TPHT Flattened shows low measured latency across this pilot; Chained has the smallest nonmissing reported table payload at 95% (87,092 B), but native and local memory definitions differ, and standard-library allocation is unmeasured. Basic Bubble-up is a finite diagnostic deletion extension, not the original theorem, and is excluded from complete 95% dynamic cohorts. Appendix C is finite and its costly rebuilds remain included. Advanced/Appendix B participate in static only. Partner Hashing, DMPP06 and Siegel are still partial/conditional and not comparable full dynamic dictionaries. No formal ranking, no HF-Score. Timings are per-operation steady_clock measurements, not throughput or equivalent 64-bit-value workloads. Static and dynamic tracks differ and must not be combined.

Algorithms 4/5 v0.35.0 failure traced to non-fast-forward archival push (27/27 tests, sanitizer, 60 observations and artifact all passed); historical results workflow now uploads artifacts without replacing versioned evidence on main.

[All results and raw logs](https://github.com/ZJY-HSBL/HashFrontier/tree/main/results/v0.37.0-shared-trace) · [summary](https://github.com/ZJY-HSBL/HashFrontier/blob/main/results/v0.37.0-shared-trace/summary.csv) · [completeness](https://github.com/ZJY-HSBL/HashFrontier/blob/main/results/v0.37.0-shared-trace/completeness.csv)

![95% dynamic update P99](https://github.com/ZJY-HSBL/HashFrontier/blob/main/figures/v0.37.0-shared-trace-p99.svg)
