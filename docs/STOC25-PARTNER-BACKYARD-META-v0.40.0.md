# Partner Hashing Section 4 backyard metadata, v0.40.0
Source: supplied arXiv:2503.13628v1 PDF pp.18–19 (printed pp.17–18), metadata for the backyard. Per-bin overflow linked lists and free slot are stored in advanced RAM. Here each node uses two radix-encoded fields (next and previous), one head per bin, and one hole field. Null uses zero. Node index equals physical backyard index. The persistent links, heads and hole are not external arrays. The separate fixed-key Advanced RAM fixture is not the same dynamic frontyard, and backyard key-to-position retrieval still uses external unordered_map. Taking a donor only removes it from the backyard; actual frontyard insertion is not implemented in this module. Finite sizes and digit layout are diagnostic choices, not asymptotic bounds.
Multiword list updates are staged on a whole Advanced RAM candidate copy for atomic admission; the individual RAM writes use the v0.38 journal but this outer copy is explicitly counted. No claim of constant time, complete DMPP06, complete Section 4 or Algorithm 5 retrieval update. Rejected transactions leave physical encoding and key set unchanged. 48 configurations, 300 alternating direct-delete/donor attempts per case; after success insert a new unique key. If a low-budget insert fails retry at budget 100, record retry. Full list and RAM oracle after operations; forced zero allowance abort. No HF-Score.

## Verified results

[Independent metadata cloud run 46396690880](https://github.com/ZJY-HSBL/HashFrontier/actions/runs/46396690880): 48/48 finite configurations, 14,400 deletion/donor attempts, 10,824 completed replacement cycles, 3,624 successful donor removals, 3,576 missing donors, zero observed metadata admission failures in the matrix; 25,272 oracle checks, 98,728 encoded word writes, 21,648 outer full Advanced RAM staging copies. Native and ASan/UBSan forced-abort regression passed.

| Dense budget | Attempts | Completed cycles | Donor removals | Missing donors | Oracle checks | Outer staging copies |
|---:|---:|---:|---:|---:|---:|---:|
| 4 | 7200 | 5412 | 1812 | 1788 | 12636 | 10824 |
| 100 | 7200 | 5412 | 1812 | 1788 | 12636 | 10824 |

Per-bin overflow list links, heads and the free-slot position are stored in Advanced RAM. The fixture uses independent fixed front keys, an external backyard key-to-position map and a separate outer candidate copy for atomic multiword publication. Donor removals do not perform actual frontyard insertion. This is not the completed Section 4 table or Algorithm 5 retrieval update, and no time or space bound is claimed. Source: user-provided arXiv:2503.13628v1 PDF pp.18–19.

[Long shared-trace run 46396461959](https://github.com/ZJY-HSBL/HashFrontier/actions/runs/46396461959) launched on isolated branch research/v0.40.0-long-trace: 65,536 requested slots, 320 cycles, 12 dynamic variants, 9 traces, 108 attempts. At publication preparation the run was still in progress, with no verified final results. Its script and protocol are included here, its eventual raw evidence must be verified separately before reporting. Static results v0.37.0 preserved. No formal L3 or HF-Score.

[Metadata raw CSV](https://github.com/ZJY-HSBL/HashFrontier/blob/main/results/v0.40.0-partner-backyard-meta/raw.csv) · [Audit](https://github.com/ZJY-HSBL/HashFrontier/blob/main/results/v0.40.0-partner-backyard-meta/audit.json)

![Backyard metadata finite audit](https://github.com/ZJY-HSBL/HashFrontier/blob/main/figures/v0.40.0-partner-backyard-meta.svg)
