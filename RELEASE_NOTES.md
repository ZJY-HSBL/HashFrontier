# v0.28.0 — finite GF257 polynomial rank diagnostic

## Verified independent cloud results

[Run 46216204992](https://github.com/ZJY-HSBL/HashFrontier/actions/runs/46216204992) produced all 540 observations and passed the finite-field and graph tests (75,568 checks; 3,354,957 visited subsets) and ASan/UBSan. Intel Xeon 6975P-C, Ubuntu 24.04, GCC 13.3.0.

| Right/left ratio | MT certified / 90 | Field4 certified / 90 | MT median build ns | Field4 median build ns |
|---|---:|---:|---:|---:|
| 1/2 | 0 | 0 | 4011.0 | 5113.5 |
| (n-1)/n | 64 | 62 | 4029.5 | 5437.0 |
| 2 | 89 | 89 | 4035.5 | 5536.0 |

Field4 rejected 1,090 field draws before successful rank generation across 270 graphs; all graphs were generated without exhausting the eight retry limit. The half-sized compression problem remains unresolved. No improvement in certification success is established. The seed source remains pseudorandom, and explicit adjacency remains stored. Results are exploratory, not proof of Siegel's asymptotic construction.

[Raw](https://github.com/ZJY-HSBL/HashFrontier/blob/main/results/v0.28.0-siegel-field/raw.csv) · [Summary](https://github.com/ZJY-HSBL/HashFrontier/blob/main/results/v0.28.0-siegel-field/summary.csv) · [Audit](https://github.com/ZJY-HSBL/HashFrontier/blob/main/results/v0.28.0-siegel-field/audit.json) · [Environment](https://github.com/ZJY-HSBL/HashFrontier/blob/main/results/v0.28.0-siegel-field/environment.txt)

![Finite graph certificates](https://github.com/ZJY-HSBL/HashFrontier/blob/main/figures/v0.28.0-siegel-field-certification.svg)
