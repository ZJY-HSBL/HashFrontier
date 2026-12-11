# Native watch v0.43.0 verified diagnostic

Pinned source 5064a381fd3b7a540594fadd6f7595fdcc748a6c. The author tests/qfhm_wrapper.h normalizes all hm_lookup/hm_remove statuses except QF_DOESNT_EXIST; native qft_query returns 0 on found and QF_DOESNT_EXIST on miss, qft_remove returns a nonnegative distance on success. This diagnostic calls native hm_* directly and checks those conventions, without patching author source. Regenerate the three TRHM 95% traces, compare SHA-256 with v0.42.0, replay the same oracle checks up to the observed cycle. During the target cycle probe the previously observed victim before the first mutation and after each erase/insert. Record raw mutation status, victim lookup status, expected membership, operation key, operation index, metadata rebuild countdown and element count before/after the last mutation. GZHM on identical traces and victim is a control; completion means through target cycle, not 320. Extra reads alter the operation sequence, so this is a diagnostic, not an exact replay or latency benchmark. Raw error codes and any failure before the target are retained. No claim of root cause until demonstrated. No author modification or HF-Score.

## Verified results

[Run 48764627185](https://github.com/ZJY-HSBL/HashFrontier/actions/runs/48764627185) completed successfully. All three TRHM 95% traces still fail using direct hm_* calls, and all three GZHM controls complete the same target-cycle prefix. The regenerated traces match the archived hashes. The author core remains unchanged. AMD EPYC 9V74 runner; no timing comparison.

| Seed | TRHM cycle | First detected phase | Operation index | Native mutation/lookup return | Monitored victim lookup |
|---:|---:|---|---:|---:|---:|
| 101 | 124 | insert | 2582 | 393 | -3 |
| 102 | 128 | insert | 2557 | 764 | -3 |
| 103 | 134 | full_scan | 239 | -3 | 0 |

For seed 101, insertion of 6373561984789362019 is followed by failure to retrieve the still-live 6406072157668714144. The insertion returns 393 and the element count changes 61728 to 61729. Seed 102: insertion of 16699921581279177646 is followed by failed lookup of still-live 16739276588538607410; insertion returns 764 and element count 61703 to 61704. Previous watch checks succeeded. For seed 103, the monitored victim remains retrievable through the target-cycle mutations, but full scan finds a different still-live key (3532237955867143411) with native status -3. Therefore only two cases have a localized mutation boundary; the third is not localized. All three controls complete through their target cycles, not an additional 320-cycle run.

The wrapper is not needed to produce these failures: direct qft-backed hm_lookup returns QF_DOESNT_EXIST (-3), even though the key is in the reference set. This shows lookup-level divergence, not necessarily physical loss of the key. Extra watch reads change the observation sequence; earlier exact replay established failure reproducibility separately. No causal claim about rebuilds, tombstones, block offsets or the theoretical algorithm. The countdown was zero before/after the two localized mutations; this is not evidence that a rebuild occurred. No code fix to authors' core, no formal L3 or HF-Score.

[Raw CSV](https://github.com/ZJY-HSBL/HashFrontier/blob/main/results/v0.43.0-native-watch/watch.csv) · [Audit](https://github.com/ZJY-HSBL/HashFrontier/blob/main/results/v0.43.0-native-watch/audit.json) · [Original source commit](https://github.com/saltsystemslab/ZombieHT/tree/5064a381fd3b7a540594fadd6f7595fdcc748a6c)
