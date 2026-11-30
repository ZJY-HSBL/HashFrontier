# STOC25 Partner Hashing §4 finite failure recovery (v0.34.0)

Based on the §4 failure-rebuild rule documented in v0.33.0 and [the author preprint](https://arxiv.org/html/2503.13628). Current-turn source retrieval was unavailable; this is a conditional implementation of the previously documented rule, not a newly verified complete Section 4 reconstruction.

A failed direct deletion snapshots all live physical keys and logical RAM words, reselects the existing finite seeded bin hash, partitions the keys, rejects underfilled front buckets, stages a fresh Section 3/4 dictionary with encoded RAM, restores occupied RAM words and retries deletion. Only a verified candidate with the requested key absent and exactly one backyard hole is committed; exhausted candidates leave the prior logical state and active hash seed intact. Attempt limit 64 is an engineering choice, not the theoretical retry law. No new algorithm is proposed. Full advanced RAM, DMPP06 and implicit metadata remain missing. Extra snapshot and staging allocation is explicit; no claimed constant-time or space bound. A failed deletion may advance internal diagnostic counters or RNG state; rollback is logical, not byte-for-byte.

Matrix: 4/8/16 bins, 8/16 front slots, 1/4/8 initial donors/bin, 5 seeds, 300 attempted deletions, limits 0 and 64, 180 cases. Initial states match by seed/config, but after success/failure diverges, generated operations depend on current state and active hash; do not treat as paired traces or latency comparison. Report direct, recovered, exhausted, underfilled, RAM staging failure, retry failure, scanned keys and written words. C++ oracle verifies keys and RAM after each deletion and insertion. No HF-Score.

## Verified results

[Independent cloud run 46387682778](https://github.com/ZJY-HSBL/HashFrontier/actions/runs/46387682778) succeeded: 180/180 cases, 54,000 deletion attempts, 46,680 completed replacement cycles, 101,040 state-oracle checks, native and ASan/UBSan regression. With retry limit 64: 3,922 direct failures triggered recovery, 1,484 recovered, 2,438 exhausted; 178,408 candidates (176,223 underfilled, 701 retry failures, 1,484 committed, zero RAM-staging failures observed). All rejected requests retain the original logical state and active seed.

| Initial donors/bin | Attempts per strategy | No rebuild completed | Limit 64 completed | Recovered with limit 64 | Exhausted with limit 64 |
|---|---:|---:|---:|---:|---:|
| 1 | 9,000 | 5,110 | 6,573 | 1,041 | 2,427 |
| 4 | 9,000 | 8,143 | 8,989 | 405 | 11 |
| 8 | 9,000 | 8,865 | 9,000 | 38 | 0 |
| Total | 27,000 | 22,118 | 24,562 | 1,484 | 2,438 |

The candidate loop examined 27,599,096 key incidences and attempted 9,228 logical RAM-word restorations, not distinct keys or measured runtime. The workload is state dependent; after divergent updates these are not paired identical operations. The finite bounded retry, explicit snapshot, external retrieval, staging memory and seeded bin hash do not implement the paper's theoretical guarantees. Current-turn original source retrieval unavailable; implementation follows the previously documented Section 4 rule, not a claim of full paper verification. Advanced RAM and Section 5 resizing remain open. No HF-Score.

[Raw](https://github.com/ZJY-HSBL/HashFrontier/blob/main/results/v0.34.0-partner-rebuild/raw.csv) · [Audit](https://github.com/ZJY-HSBL/HashFrontier/blob/main/results/v0.34.0-partner-rebuild/audit.json)

![Finite rebuild audit](https://github.com/ZJY-HSBL/HashFrontier/blob/main/figures/v0.34.0-partner-rebuild.svg)
