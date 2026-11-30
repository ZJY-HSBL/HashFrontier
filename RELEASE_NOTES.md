# v0.38.0 — paired local rollback for Partner Hashing advanced RAM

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
