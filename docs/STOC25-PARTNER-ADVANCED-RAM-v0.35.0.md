# Partner Hashing finite advanced RAM scheduling (v0.35.0)

Source: user-supplied arXiv:2503.13628v1 (2025-03-17), PDF pp.15–17 (printed pp.14–16), Algorithm 10, Figure 4, Algorithm 11, Claim 4.5. SHA256 of supplied PDF: 2931b51ce2f2f29c1001061758196da011eab223e17a14be96b8ce5242b4a04c. DMPP06 arXiv:cs/0512081v1 and Siegel SIAM 2004 DOI 10.1137/S0097539701386216 also supplied; no copyrighted PDF is committed.

Two actual independent partner-encoded basic RAM groups each have m/2 bins, mB/8 words and alphabet [m/4]. Advanced RAM uses mB/10 dense words; sparse values override dense values. A new pending address is enqueued once; later writes replace the pending value without duplication. The dense drain uses a shared sample budget (100 in the paper), no deterministic fallback scan; failed writes restore their exact old pair and retain pending data. Sparse writes have a separate finite 100-sample cap. The external FIFO stores addresses explicitly, not within the final mB/40 sparse RAM words; address representation in those words remains a dependency. Queue entry cap min(mB/40,floor(sqrt(B))) is a diagnostic finite bound, not the paper's asymptotic constant. Failed enqueue/write is reported unchanged rather than invoking whole-table rebuild. The basic RAM's seeded masks and external retrieval oracle remain unchanged, and sampling uses finite PRNG modulo B, not the theorem's random source. Dense initialization uses the previous finite scan fallback; runtime drain does not. This is an isolated fixed-key conditional implementation, not integrated with backyard updates, not a proof of Claim 4.5, not implicit metadata or Theorem 4.1.

72 finite runs: m=8/16/32, B=20/40, seeds 1..3, budgets 0/1/4/100, 500 writes. Zero budget is a negative control. Each attempted operation checked against explicit reference words and both encoded pair invariants. Record queue occupancy, duplicate overwrite, budget stops, failed admissions, actual sample counts. No latency or HF-Score.

## Verified results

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
