# Partner Hashing v0.38.0 — paired local rollback audit

Source: user-supplied arXiv:2503.13628v1 PDF p.17, printed p.16, Algorithm 11 lines 13–18: if the dense write gives up, the sparse pending update must stay intact. This is a finite engineering refactor of v0.36.0, not a new hashing algorithm. The two implementations share identical queue layout, sampling and write logic. Full-copy reference remains available. Journal transactions log the old and new physical partner positions per changed word, undo swaps in reverse order and restore RNG state, population and internal counters on abort. No full sparse RAM copy in journal runtime; temporary vector of touched entries still exists, plus external masks and retrieval. The sparse pop is staged before dense write, rolled back if dense budget expires, and committed only on success. No claim of zero scratch space, theorem complexity or complete Figure 5 integration. No latency or HF-Score.

Same paired workload as v0.36.0: 72 configurations, 300 attempts each, identical initial keys/masks and operation sequence in each pair; compare accepted/rejected outcomes, both full encodings (including actual physical keys, masks, retrieval maps, RNG and population), decoded RAM and queue invariants after every attempted operation. Count full copies, journal transactions and entries, rollback events, and max entries per transaction. Dedicated forced partial failure and repeated-slot rollback tests cover failures not naturally seen in the matrix. Historical v0.36.0 numbers not used as current measurements; copy variant rerun in same process.


## Verified results

[Independent cloud run 46394017244](https://github.com/ZJY-HSBL/HashFrontier/actions/runs/46394017244): 72/72 paired configurations, 21,600 identical write attempts per variant, 21,672 exact state comparisons including physical slots, masks, external retrieval, RNG and population; 15,809 accepted writes and 5,791 queue-full rejections per variant. The original full-copy reference performed 30,023 copies; journal variant performed zero, with 30,023 local transactions, 106,146 recorded changed-word entries, 1,355 rollbacks, and at most nine entries per transaction. Native and ASan/UBSan forced partial failure, repeated-slot rollback and commit tests passed. Initial compile error in run 46393908879 corrected in dabdd40; both runs retained.

| Dense budget | Full-copy reference copies | Journal copies | Journal entries | Journal rollbacks | Max entries/transaction |
|---:|---:|---:|---:|---:|---:|
| 0 | 2046 | 0 | 2147 | 0 | 7 |
| 1 | 6220 | 0 | 26260 | 1197 | 9 |
| 4 | 10957 | 0 | 39297 | 158 | 7 |
| 100 | 10800 | 0 | 38442 | 0 | 6 |

This is an engineering refactor preserving finite Algorithm 11 behavior, not a new algorithm. The temporary undo vector and external retrieval/masks still exist; test oracle equality is intentionally outside runtime operations. No wall-clock speedup measured, no complete theoretical RAM or Figure 5 integration, no constant-time guarantee, no HF-Score. Unified cross-paper pilot v0.37.0 remains intact.

[Raw](https://github.com/ZJY-HSBL/HashFrontier/blob/main/results/v0.38.0-partner-journal/raw.csv) · [Audit](https://github.com/ZJY-HSBL/HashFrontier/blob/main/results/v0.38.0-partner-journal/audit.json)

![Paired rollback diagnostics](https://github.com/ZJY-HSBL/HashFrontier/blob/main/figures/v0.38.0-partner-journal.svg)
