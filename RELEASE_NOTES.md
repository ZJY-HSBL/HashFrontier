# v0.35.0 — STOC25 Algorithms 10/11 conditional advanced RAM

[Independent cloud run 46389376260](https://github.com/ZJY-HSBL/HashFrontier/actions/runs/46389376260) succeeded: 72/72 cases, 36,000 attempted writes, 28,590 accepted, 7,410 queue-cap rejections, 36,072 state-oracle checks. Native and ASan/UBSan regressions passed.

| Dense sample budget | Attempts | Accepted | Queue rejected | Dense stops | Pending at end (sum across runs) | Max samples per write |
|---:|---:|---:|---:|---:|---:|---:|
| 0 | 9,000 | 3,860 | 5,140 | 0 | 90 | 0 |
| 1 | 9,000 | 6,730 | 2,270 | 2,426 | 56 | 1 |
| 4 | 9,000 | 9,000 | 0 | 256 | 1 | 4 |
| 100 | 9,000 | 9,000 | 0 | 0 | 0 | 13 |

Two actual independent partner-pair encoded basic RAM groups implement dense and sparse value storage, sparse read precedence, duplicate suppression, budget-limited dense draining and exact pair rollback on unsuccessful writes. There were no sparse-write rejections in this matrix. Queue and logical-key retrieval remain external, and the current implementation does not share a live mutable frontyard with the backyard. The finite queue cap and sparse sample cap are diagnostic choices. No proof of Claim 4.5, no complete Theorem 4.1, no latency ranking or HF-Score. The uploaded PDFs were read; only bibliographic identifiers and source SHA-256 are recorded, not the PDF files themselves.

[Raw](https://github.com/ZJY-HSBL/HashFrontier/blob/main/results/v0.35.0-partner-advanced/raw.csv) · [Audit](https://github.com/ZJY-HSBL/HashFrontier/blob/main/results/v0.35.0-partner-advanced/audit.json)

![Advanced RAM audit](https://github.com/ZJY-HSBL/HashFrontier/blob/main/figures/v0.35.0-partner-advanced.svg)
