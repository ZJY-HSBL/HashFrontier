# v0.41.0 — long shared-trace acceptance

99/108 complete, nine preserved failures (Basic Bubble-up 6, TRHM 3), 85,700,160 completed replacement cycles across successful runs. 9 binary trace hashes verified against 108 outcomes; author core hashes match v0.37.0. See [complete report](https://github.com/ZJY-HSBL/HashFrontier/blob/main/docs/SHARED-TRACE-ACCEPTANCE-v0.41.0.md). Different cloud host than v0.37.0; no cross-host causal slowdown or formal HF-Score claim.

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

[Run](https://github.com/ZJY-HSBL/HashFrontier/actions/runs/46396461959) · [Raw evidence](https://github.com/ZJY-HSBL/HashFrontier/tree/main/results/v0.40.0-long-trace)
