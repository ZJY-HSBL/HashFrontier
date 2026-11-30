# v0.34.0 — STOC25 Section 4 conditional failure recovery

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
