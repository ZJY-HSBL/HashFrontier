# v0.29.0 — finite Siegel local-expansion structural audit

## Independently verified cloud results

[Cloud run 46217005303](https://github.com/ZJY-HSBL/HashFrontier/actions/runs/46217005303) completed all 540 candidates. AMD EPYC 9V74, Ubuntu 24.04, GCC 13.3.0. Regression enumerated 1,536,678 subsets; ASan/UBSan passed. Actual full candidate audit enumerated 10,244,520 subsets with no early exit.

| Right size | Candidates | Local expansion | Unique neighbor | GF(2) independence | Structurally impossible local expansion |
|---|---:|---:|---:|---:|---:|
| n/2 | 180 | 0 | 0 | 4 | 40 |
| 3n/4 | 180 | 0 | 57 | 82 | 0 |
| n-1 | 180 | 11 | 117 | 142 | 0 |

Local expansion implies the unique-neighbor condition; the latter implies GF(2) independence. The reverse implications do not hold. A failed sufficient certificate is not a failed exact independence test. Four half-size graphs passed the GF(2) test, but none passed the original local-expander/peelable tests. 174 compressed peel-certified base graphs were squared and checked for distinct product adjacency for every pair, totaling 58,525,184 row and pair checks. These are **pair checks, not exhaustive order-four certificates of the product**. The finite structural audit does not establish efficient large-scale construction, exact independent PRNG outputs, or asymptotic guarantees. No new hashing algorithm is proposed.

[Raw](https://github.com/ZJY-HSBL/HashFrontier/blob/main/results/v0.29.0-siegel-expander/raw.csv) · [Summary](https://github.com/ZJY-HSBL/HashFrontier/blob/main/results/v0.29.0-siegel-expander/summary.csv) · [Audit](https://github.com/ZJY-HSBL/HashFrontier/blob/main/results/v0.29.0-siegel-expander/audit.json) · [Environment](https://github.com/ZJY-HSBL/HashFrontier/blob/main/results/v0.29.0-siegel-expander/environment.txt)

![Finite graph certificate hierarchy](https://github.com/ZJY-HSBL/HashFrontier/blob/main/figures/v0.29.0-siegel-expander-certificate.svg)
