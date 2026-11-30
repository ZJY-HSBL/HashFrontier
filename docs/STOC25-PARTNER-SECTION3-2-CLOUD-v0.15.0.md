# STOC 2025 Partner Hashing §3.2 / Algorithms 6–8: cloud pilot

**Partial oracle-backed implementation, not full partner hashing.**

Pinned paper: Bender, Kuszmaul, Zhou, [arXiv:2503.13628](https://arxiv.org/abs/2503.13628).

**60/60** measured configurations; 4 bin counts × 3 bin sizes × 5 seeds.

## Actual GitHub Actions timings (B = 32; five-seed median, ns/attempt)

| Bins | Hit | Miss | RAM write | Delete including O(n) rollback snapshot | Insert |
|---:|---:|---:|---:|---:|---:|
| 8 | 10.30 | 11.94 | 53.51 | 5177.80 | 48.31 |
| 16 | 10.31 | 12.36 | 54.40 | 10017.40 | 47.84 |
| 32 | 10.39 | 12.55 | 46.52 | 17760.70 | 53.20 |
| 64 | 10.63 | 12.56 | 37.95 | 34771.40 | 55.77 |

![Actual hit timings](../figures/hit_ns_op.svg)
![Actual RAM write timings](../figures/ram_write_ns_attempt.svg)
![Actual rollback-aware delete timings](../figures/delete_ns_attempt.svg)

## Scope and important deviations

- Retrieval map, bin counts and random masks remain external: Algorithms 4–5 are **not implemented**.
- Keys are preselected to balance initial bin occupancy; this is a finite-test setup.
- Failed pairing writes are retained in the counts. Delete uses full-copy rollback, so the measured delete time does **not** reflect the paper’s O(1) bound.
- §4 fixed-size strong theorem, §5 resizing and the complete no-metadata table are **not reproduced**.
- These are cloud-VM exploration results, **not HF-Score** or a cross-paper ranking.

[Original rows](../results/stoc25-partner-section3-2/raw.csv) · [Strict summary](../results/stoc25-partner-section3-2/summary.csv) · [Provenance](../results/stoc25-partner-section3-2/audit.json) · [Environment](../results/stoc25-partner-section3-2/environment.txt)
