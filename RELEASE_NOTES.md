# v0.31.0 — finite auxiliary polynomial seed and Theorem 4 parameter feasibility

[Independent cloud run 46384643329](https://github.com/ZJY-HSBL/HashFrontier/actions/runs/46384643329) passed, including C++ native and ASan/UBSan regression, strict matrix audit and archival. 152 finite graph fixtures (15 certified bases), 16,256 equivalent product-key evaluations, 21,920 exact-or-sampled output rank checks, 1,120 exhaustive GF(4) histogram bins, and all 255 GF(256) nonzero inverses checked. The three evaluation paths agree. Uniform independent polynomial coefficients are the mathematical premise; MT coefficients in the executable are reproducible fixtures, not a proof of entropy. The graph source is NOT upgraded to Theorem 4.

The separately calculated k=1 parameter grid has 1,008 rows: 70 meet the screened sufficient inequalities and shape constraints, 11 of those meet the one-million table-read budget, none meet the 256 GiB modeled payload budget. The smallest admissible log2(n) in this grid is 384. The minimum-payload admissible row has epsilon=1/3, d=64, kappa=4, r=1, c=3, 262,144 table reads, 3.40e38 base vertices and approximately 1.20e41 total modeled bytes. This is neither a measured allocation nor an impossibility proof beyond the grid. No full Siegel, DMPP06, Partner Hashing, or HF-Score.

[Raw finite tests](https://github.com/ZJY-HSBL/HashFrontier/blob/main/results/v0.31.0-siegel-seeds/raw.csv) · [Calculated parameters](https://github.com/ZJY-HSBL/HashFrontier/blob/main/results/v0.31.0-siegel-seeds/parameters.csv) · [Audit](https://github.com/ZJY-HSBL/HashFrontier/blob/main/results/v0.31.0-siegel-seeds/audit.json)

![Parameter screen](https://github.com/ZJY-HSBL/HashFrontier/blob/main/figures/v0.31.0-siegel-seeds-certificate.svg)
