# v0.41.0 — long shared-trace experiment acceptance

Source run: [46396461959](https://github.com/ZJY-HSBL/HashFrontier/actions/runs/46396461959), archive commit f4dfe24670c2c5ef23aa57fbb238433796e85f9a. The raw 135,335,248-byte compressed artifact contains all nine binary traces, SHA-256 manifest and logs: [artifact 15369682150](https://github.com/ZJY-HSBL/HashFrontier/actions/runs/46396461959/artifacts/15369682150). Artifact availability depends on GitHub retention. CSVs, manifest, per-attempt logs and author SHA files are permanently archived in results/v0.40.0-long-trace. Traces are reproducible from the frozen generator and seeds, not duplicated in git.

Audit: 108 unique algorithm/load/seed combinations, 99 complete, 9 failed, all fingerprints match the nine recorded trace SHA-256 entries. All 99 complete rows match the manifest, expected operation counts and membership checks. Author-core hashes are byte-identical to v0.37.0. Across complete runs: 85,700,160 insertions, 85,700,160 deletions, 4,055,040 sampled successful queries and 4,055,040 sampled unsuccessful queries, excluding initialization and full-cycle correctness scans. GitHub Actions success means the experiment harness archived all outcomes, NOT all algorithms succeeded.

Environment: AMD EPYC 7763, Ubuntu 24.04, GCC 13.3. v0.37.0 used Intel Xeon 6975P-C. Compare within each campaign; do not attribute cross-campaign time changes solely to increased scale/churn.

## 70% load

| Algorithm | Complete | Hit ns | Miss ns | Insert ns | Delete ns | Update P99 ns | Reported bytes |
|---|---:|---:|---:|---:|---:|---:|---:|
| std_unordered_set | 3/3 | 79.517 | 73.382 | 81.806 | 113.303 | 160.0 | — |
| linear_tombstone | 3/3 | 57.964 | 125199.959 | 128341.527 | 71.582 | 213378.0 | 1048576.0 |
| linear_backshift | 3/3 | 47.72 | 53.139 | 54.101 | 90.864 | 221.0 | 1048576.0 |
| robin_hood | 3/3 | 52.377 | 57.405 | 85.563 | 73.49 | 260.0 | 1048576.0 |
| tpht_flatten | 3/3 | 54.898 | 48.012 | 53.79 | 58.202 | 91.0 | 1066545.0 |
| tpht_chained | 3/3 | 74.96 | 60.608 | 81.616 | 95.791 | 161.0 | 620368.0 |
| bubble_up_basic | 3/3 | 167.681 | 201.931 | 270.666 | 170.016 | 641.0 | 1048576.0 |
| bubble_appendix_c | 3/3 | 81.876 | 98.603 | 931.644 | 75.865 | 1001.0 | 1048576.0 |
| zombie_RHM | 3/3 | 64.225 | 54.629 | 123.061 | 125.768 | 461.0 | 950952.0 |
| zombie_TRHM | 3/3 | 78.151 | 64.383 | 124.458 | 88.356 | 210.0 | 959464.0 |
| zombie_GZHM | 3/3 | 74.725 | 63.291 | 199.938 | 82.91 | 321.0 | 959464.0 |
| zombie_GZHM_ADAPTIVE | 3/3 | 74.455 | 62.916 | 186.231 | 83.622 | 301.0 | 959464.0 |

## 85% load

| Algorithm | Complete | Hit ns | Miss ns | Insert ns | Delete ns | Update P99 ns | Reported bytes |
|---|---:|---:|---:|---:|---:|---:|---:|
| std_unordered_set | 3/3 | 82.387 | 80.957 | 88.691 | 115.843 | 170.0 | — |
| linear_tombstone | 3/3 | 67.864 | 93210.733 | 101395.206 | 79.154 | 139671.0 | 1048576.0 |
| linear_backshift | 3/3 | 51.032 | 68.503 | 64.566 | 151.17 | 511.0 | 1048576.0 |
| robin_hood | 3/3 | 56.417 | 62.652 | 162.493 | 106.372 | 701.0 | 1048576.0 |
| tpht_flatten | 3/3 | 55.159 | 47.966 | 55.578 | 58.529 | 101.0 | 1066545.0 |
| tpht_chained | 3/3 | 78.08 | 64.869 | 86.675 | 101.695 | 171.0 | 620368.0 |
| bubble_up_basic | 0/3 | — | — | — | — | — | — |
| bubble_appendix_c | 3/3 | 74.543 | 82.106 | 1814.069 | 71.928 | 2214.0 | 1048576.0 |
| zombie_RHM | 3/3 | 66.029 | 57.938 | 201.036 | 278.337 | 1382.0 | 950952.0 |
| zombie_TRHM | 3/3 | 79.986 | 66.93 | 155.509 | 90.247 | 381.0 | 959464.0 |
| zombie_GZHM | 3/3 | 74.207 | 64.715 | 285.875 | 83.172 | 490.0 | 959464.0 |
| zombie_GZHM_ADAPTIVE | 3/3 | 75.122 | 65.764 | 264.357 | 83.232 | 461.0 | 959464.0 |

## 95% load

| Algorithm | Complete | Hit ns | Miss ns | Insert ns | Delete ns | Update P99 ns | Reported bytes |
|---|---:|---:|---:|---:|---:|---:|---:|
| std_unordered_set | 3/3 | 84.114 | 83.254 | 92.878 | 117.338 | 171.0 | — |
| linear_tombstone | 3/3 | 96.068 | 71221.715 | 77103.904 | 108.447 | 98504.0 | 1048576.0 |
| linear_backshift | 3/3 | 57.073 | 245.244 | 149.793 | 459.978 | 2355.0 | 1048576.0 |
| robin_hood | 3/3 | 74.11 | 80.596 | 597.01 | 341.647 | 3556.0 | 1048576.0 |
| tpht_flatten | 3/3 | 55.213 | 48.119 | 56.873 | 59.241 | 110.0 | 1066545.0 |
| tpht_chained | 3/3 | 80.45 | 68.673 | 89.935 | 105.469 | 180.0 | 620368.0 |
| bubble_up_basic | 0/3 | — | — | — | — | — | — |
| bubble_appendix_c | 3/3 | 70.102 | 70.8 | 7134.839 | 70.542 | 12303.0 | 1048576.0 |
| zombie_RHM | 3/3 | 65.96 | 58.168 | 599.634 | 1243.401 | 7965.0 | 950952.0 |
| zombie_TRHM | 0/3 | — | — | — | — | — | — |
| zombie_GZHM | 3/3 | 72.137 | 63.731 | 658.085 | 84.024 | 2053.0 | 959464.0 |
| zombie_GZHM_ADAPTIVE | 3/3 | 73.342 | 65.117 | 556.974 | 83.692 | 1913.0 | 959464.0 |

## Failure inventory

- Basic Bubble-up, 85% and 95%, all three seeds each: core eviction limit (exit 2). Finite implementation with diagnostic deletion extension, not a refutation of SODA25.
- Author TRHM, 95%, all three seeds: two silent loss of live key reports and one hit correctness failure (exit 2). These are observed failures through the pinned author wrapper under this exact workload. Root cause and first faulty update are not yet established. Previous long-run evidence differs in failure mode; do not infer a universal theorem failure.
- All other dynamic variants complete 9/9; no failed or incomplete row has latency imputed.

## Findings

TPHT Flattened has the smallest measured combined update P99 at all three loads (91/101/110 ns), and insertion medians 53.790/55.578/56.873 ns. At 95% it also has the smallest sampled miss, insert and delete latencies. Linear Backshift has lower hit latency at 70% and 85%. TPHT Chained reports 620,368 bytes vs Flattened 1,066,545 bytes at 95%; memory definitions differ, standard-library allocation unmeasured. Among completed 95% cohorts, Zombie Adaptive and GZHM have update P99 of 1,913 and 2,053 ns; linear tombstone 98,504 ns, with miss median-of-run-means 71,221.715 ns/op. Tombstones are not cleaned in this control, so this is a specific implementation behavior, not all linear probing. Appendix C's rebuild costs remain included. All values in tables are medians of three run-level statistics, not pooled latencies. Static.csv is an empty header-only placeholder: no static runs in this campaign. No formal L3 or HF-Score; no 64-bit value-equivalence or comparable allocator accounting. Partner Hashing incomplete and excluded.

[Previous short pilot](SHARED-TRACE-PILOT-v0.37.0.md) · [long trace protocol](SHARED-TRACE-LONG-v0.40.0.md) · [raw outcomes](../results/v0.40.0-long-trace/) 
