# v0.33.0 — STOC25 Section 4 finite backyard routing

[Independent cloud run 46386728875](https://github.com/ZJY-HSBL/HashFrontier/actions/runs/46386728875) succeeded: 90/90 cases, 90,000 deletion attempts, 71,116 accepted replacement cycles, 59,644 frontyard promotions, 11,472 direct backyard deletions, 18,884 missing-donor rejections, 161,386 state-oracle checks. 630 initial encoded RAM writes succeeded, no observed frontyard rollback rejection; native and ASan/UBSan regression passed. All failures retained.

| Initial donors/bin | Attempts | Promotions | Missing-donor rejections | Accepted replacement cycles |
|---|---:|---:|---:|---:|
| 1 | 30,000 | 15,577 | 13,190 | 16,810 |
| 4 | 30,000 | 22,111 | 3,897 | 26,103 |
| 8 | 30,000 | 21,956 | 1,797 | 28,203 |

The finite implementation combines existing Section 3 partner encoding with per-bin indexed overflow lists, direct insertion into the sole backyard hole, and same-bin promotion after frontyard deletion. It retains external retrieval maps and metadata. Missing donors cause unchanged rejection instead of the paper's complete rebuild. Deliberately balanced initialization and mixed bin-preserving/redistributing workloads are diagnostic fixtures, not the paper's asymptotic hash distribution. No full advanced RAM, Theorem 4.1, dynamic resizing, metadata-free or constant-time guarantee, value dictionary, or HF-Score. No performance ranking.

[Raw](https://github.com/ZJY-HSBL/HashFrontier/blob/main/results/v0.33.0-partner-backyard/raw.csv) · [Audit](https://github.com/ZJY-HSBL/HashFrontier/blob/main/results/v0.33.0-partner-backyard/audit.json)

![Finite backyard failure audit](https://github.com/ZJY-HSBL/HashFrontier/blob/main/figures/v0.33.0-partner-backyard-failure.svg)
