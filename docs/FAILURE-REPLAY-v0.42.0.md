# Failure replay v0.42.0 verified research replay

Regenerate the nine previously failing cases (six finite Basic Bubble-up, three pinned author TRHM) and two previously passing controls. Verify regenerated trace SHA-256 against the archived v0.40.0 manifest. Diagnostic harness preserves the same table-operation order and full oracle scan order, omits timing instrumentation, and records first observable failure phase, 1-based cycle and operation index, key and reason. Cycle zero denotes initialization. A detected query failure does not identify the exact earlier corrupting update. No extra probes before failure, no author-core changes, no latency comparison. Any nonreproduced case or process-level failure is retained. Source evidence v0.41.0.

## Verified replay results

[Run 46602814590](https://github.com/ZJY-HSBL/HashFrontier/actions/runs/46602814590) succeeded and archived 11 cases. All nine formerly failing cases reproduced a failure; both formerly passing controls completed 320 cycles. All regenerated trace SHA-256s match the archived v0.40.0 manifest. Source core hashes match the long-trace campaign. Replay environment Intel Xeon 6975P-C rather than AMD EPYC 7763. No timing comparison.

| Algorithm | Load | Seed 101 first observed cycle | Seed 102 | Seed 103 |
|---|---:|---:|---:|---:|
| Basic Bubble-up | 85% | 30 | 32 | 34 |
| Basic Bubble-up | 95% | 8 | 7 | 8 |
| Author TRHM | 95% | 124 | 128 | 134 |

Basic failures all during insertion, core eviction limit. TRHM 101: full scan lost key 6406072157668714144; 102: first sampled hit 16739276588538607410; 103: eighteenth sampled hit 3596556110775887837. Seed 103's original run detected a loss in the full scan rather than sampled hit; failure reproducibility does not mean identical first observed phase across runners. The two controls were Basic 70% seed 101 and TRHM 85% seed 101. No changes to author code or eviction limits. These are observations of implementations and adapter behavior, not a proof against the papers. Raw logs and exact indices are retained in results/v0.42.0-failure-replay. Next inspect raw native return codes (the original author wrapper normalizes most lookup/remove statuses) and track the missing key around the first observed cycle. Partner Hashing is still partial. No HF-Score.
