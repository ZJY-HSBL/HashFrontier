# STOC25 Partner Hashing §4 backyard routing (v0.33.0)

Source: Bender, Kuszmaul, Zhou, [Optimal Non-Oblivious Open Addressing](https://arxiv.org/pdf/2503.13628), §4.1, printed pp.17–18 (page images inspected), backyard metadata and key operations. Fixed-size n/n-1 key states, insertion directly to sole backyard hole, per-bin overflow linked lists indexed by backyard slot, deletion from frontyard recruits a same-bin backyard donor. A frontyard is the existing actual Section 3 partner dictionary, including nonempty encoded RAM words. The full paper stores all metadata inside advanced RAM; here it remains external (unordered_map, linked list indices, masks, counts). This is a conditional finite routing reproduction, not Theorem 4.1. Unlike paper's rebuild on missing donor, this diagnostic rejects unchanged, and also retains finite Section 3 RAM-write failures. No rebuild or Section 5 resizing yet. No constant-time/high-probability or metadata-free claim; zero is reserved as empty; key-set semantics, not a value dictionary. The doubly linked list allows direct unlink. Metadata bytes are a payload lower bound, not RSS.

Matrix: 4/8/16 bins, 8/16 slots per front bin, 1/4/8 initial donors per bin, five seeds, 1000 deletion attempts per case. Initial keys are deliberately balanced, half of subsequent replacements preserve hash bin, half may shift it. Each accepted deletion opens exactly one backyard slot, which is then filled. Failed deletions retain the prior logical state. Every state checked against key-set and RAM oracles. Actual frontyard promotions and both failure classes are retained; no latency comparison or HF-Score. The deterministic missing-donor test checks unchanged failure and hole reuse.

## Verified results

[Independent cloud run 46386728875](https://github.com/ZJY-HSBL/HashFrontier/actions/runs/46386728875) succeeded: 90/90 cases, 90,000 deletion attempts, 71,116 accepted replacement cycles, 59,644 frontyard promotions, 11,472 direct backyard deletions, 18,884 missing-donor rejections, 161,386 state-oracle checks. 630 initial encoded RAM writes succeeded, no observed frontyard rollback rejection; native and ASan/UBSan regression passed. All failures retained.

| Initial donors/bin | Attempts | Promotions | Missing-donor rejections | Accepted replacement cycles |
|---|---:|---:|---:|---:|
| 1 | 30,000 | 15,577 | 13,190 | 16,810 |
| 4 | 30,000 | 22,111 | 3,897 | 26,103 |
| 8 | 30,000 | 21,956 | 1,797 | 28,203 |

The finite implementation combines existing Section 3 partner encoding with per-bin indexed overflow lists, direct insertion into the sole backyard hole, and same-bin promotion after frontyard deletion. It retains external retrieval maps and metadata. Missing donors cause unchanged rejection instead of the paper's complete rebuild. Deliberately balanced initialization and mixed bin-preserving/redistributing workloads are diagnostic fixtures, not the paper's asymptotic hash distribution. No full advanced RAM, Theorem 4.1, dynamic resizing, metadata-free or constant-time guarantee, value dictionary, or HF-Score. No performance ranking.

[Raw](https://github.com/ZJY-HSBL/HashFrontier/blob/main/results/v0.33.0-partner-backyard/raw.csv) · [Audit](https://github.com/ZJY-HSBL/HashFrontier/blob/main/results/v0.33.0-partner-backyard/audit.json)

![Finite backyard failure audit](https://github.com/ZJY-HSBL/HashFrontier/blob/main/figures/v0.33.0-partner-backyard-failure.svg)
