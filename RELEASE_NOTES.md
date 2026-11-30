# v0.32.0 — finite prime-power CRT graph rank source and dependency gates

[Independent cloud run 46386009124](https://github.com/ZJY-HSBL/HashFrontier/actions/runs/46386009124) succeeded. 1,080 graph fixtures, 20,489,040 exact base subsets through order four, 551 exact joint-law/projection histogram bins, native and ASan/UBSan regression. The first run [46385922444](https://github.com/ZJY-HSBL/HashFrontier/actions/runs/46385922444) failed due to a Python CSV string/integer aggregation error; corrected and rerun, not counted as successful evidence.

| Source order | Right size | Candidates | Expansion pass | Peel pass | GF(2) pass |
|---|---|---:|---:|---:|---:|
| 4 | n/2 | 180 | 0 | 0 | 10 |
| 4 | 3n/4 | 180 | 0 | 54 | 85 |
| 4 | n-1 | 180 | 14 | 133 | 152 |
| min(n,4d) | n/2 | 180 | 0 | 0 | 8 |
| min(n,4d) | 3n/4 | 180 | 0 | 53 | 93 |
| min(n,4d) | n-1 | 180 | 10 | 130 | 147 |

No half-sized graph passed peelability. The tested higher order did not demonstrate improved certification. Ideal independent field coefficients are required; the experiment uses reproducible MT fixtures. No asymptotic construction or time-space guarantee, and no completed DMPP06 or Partner Hashing. Packed coefficient bits are a payload model, not entropy or RSS. The dependency-gate table records the blockers. No HF-Score. Stop repeating equivalent compressed-graph sweeps.

[Raw](https://github.com/ZJY-HSBL/HashFrontier/blob/main/results/v0.32.0-siegel-crt/raw.csv) · [Audit](https://github.com/ZJY-HSBL/HashFrontier/blob/main/results/v0.32.0-siegel-crt/audit.json) · [Gates](https://github.com/ZJY-HSBL/HashFrontier/blob/main/docs/DEPENDENCY-GATES-v0.32.0.md)

![Finite CRT graph audit](https://github.com/ZJY-HSBL/HashFrontier/blob/main/figures/v0.32.0-siegel-crt-certificate.svg)
