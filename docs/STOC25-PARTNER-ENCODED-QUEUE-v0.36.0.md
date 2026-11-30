# Partner Hashing encoded sparse FIFO (v0.36.0)

Source: supplied arXiv:2503.13628v1, PDF pp.16–18, printed pp.15–17, Figure 4 and Algorithm 11. The final mB/40 sparse words are the buffer queue. This finite implementation encodes addresses, head and count using radix m/4 digits, zero represented by an uncoupled word, in those reserved cells. A ring layout is an engineering choice (paper does not specify the digit layout). Capacity is limited by both floor(sqrt(B)) and reserved cells. No persistent external FIFO; queue metadata is decoded from actual sparse partner pairs. An external retrieval oracle, random masks, and full sparse copies for transactional staging remain; not metadata-free and not O(1). Each sparse digit write has a separate 100-sample cap, dense drain shares the specified 100-sample cap; lower budgets are negative/diagnostic controls. Failure preserves logical state; staging costs explicitly counted. Not integrated with dynamic keys, DMPP06 or full Figure 5 dependency graph. Matrix: 72 cases, m=16/32/64, B=40/80, seeds 1..3, budgets 0/1/4/100, 300 attempts. Oracle compares every word and pair invariants; dedicated queue wraparound, zero address and reset test. No latency or HF-Score.

## Verified results

[Independent cloud run 46390359684](https://github.com/ZJY-HSBL/HashFrontier/actions/runs/46390359684) succeeded: 72/72 cases, 21,600 attempted writes, 15,809 accepted, 5,791 queue-cap rejections, 21,672 reference-state checks. Native and ASan/UBSan regression passed. The finite queue encodes head, count and multiword addresses inside the final mB/40 sparse words; there is no persistent external FIFO.

| Dense sample budget | Attempts | Accepted | Queue full | Pending at end (sum) | Maximum dense samples/write |
|---:|---:|---:|---:|---:|---:|
| 0 | 5400 | 2046 | 3354 | 117 | 0 |
| 1 | 5400 | 2963 | 2437 | 102 | 1 |
| 4 | 5400 | 5400 | 0 | 0 | 4 |
| 100 | 5400 | 5400 | 0 | 0 | 10 |

No observed staging or pop failure. The 30,023 full sparse-state staging copies are explicitly counted, so this implementation cannot claim constant-time updates or no auxiliary memory. Ring layout and digit representation are finite engineering choices. The original external retrieval oracle, masks and seed state remain. No complete Figure 5/DMPP06 integration, mutable frontyard integration, Theorem 4.1 or Section 5 resizing. No latency ranking or HF-Score. Source is user-provided arXiv:2503.13628v1 PDF pp.16–18; only the derived implementation and results are committed.

[Raw](https://github.com/ZJY-HSBL/HashFrontier/blob/main/results/v0.36.0-partner-queue/raw.csv) · [Audit](https://github.com/ZJY-HSBL/HashFrontier/blob/main/results/v0.36.0-partner-queue/audit.json)

![Encoded queue diagnostic](https://github.com/ZJY-HSBL/HashFrontier/blob/main/figures/v0.36.0-partner-queue.svg)
