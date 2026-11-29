# Siegel 2004: finite post-Theorem 4 distinct-neighbor rank remapping

Source: Alan Siegel, *On Universal Classes of Extremely Random Constant-Time Hash Functions*, DOI 10.1137/S0097539701386216, author manuscript https://cs.nyu.edu/~siegel/FASTH.pdf (discussion following Theorem 4, p.30–31). For the j-th neighbor, map a rank in [0,r-j) to the j-th draw from remaining vertices; equivalently shift the rank past every already chosen position at or below the running destination. This implements the original adaptive distinctness mechanism. With independent uniform rank draws, ordered distinct tuples are equiprobable; here `mt19937_64` and `uniform_int_distribution` are finite reproducible engineering draws, NOT the theorem's high-independence hash family. We retain explicit base adjacency and random words; no asymptotic compactness or constant-time guarantee is asserted.

All candidates retained: n=16/24/32, r=n/2,n-1,2n, degree=3/4/5, seeds=1..20, k=4 (540 candidates). Failed certification is a scientific outcome, not a dropped run. Positive certificate exhausts all subsets up to size four; negative certificate stops at the first witness, with witness IDs in CSV. C++ tests independently check witness incidences and exact rank remapping for all subsets up to a nine-position range; ordered tuples are exhaustively checked through range eight/degree four. The benchmark evaluates every candidate for 100,000 queries; negative candidates are NOT certified k-independent. Timing of certification is affected by early rejection and must not be interpreted as a fair full-certification speed comparison. Byte counts are payload, not actual allocated memory.

Local reproduction:

```
g++ -std=c++20 -O2 -Iinclude tests/test_siegel_rank_graph.cpp -o /tmp/srtest && /tmp/srtest
g++ -std=c++20 -O3 -Iinclude src/bench_siegel_rank_graph.cpp -o /tmp/srbench && /tmp/srbench > /tmp/raw.csv
python3 scripts/report_siegel_rank_v027.py /tmp/raw.csv /tmp/report
python3 -m unittest discover -s tests -p test_siegel_rank_report.py -v
```

This is a finite component, not full Siegel Theorem 4, DMPP06, or Partner Hashing. No HF-Score.

## Independent cloud observations

[GitHub Actions run 46215866954](https://github.com/ZJY-HSBL/HashFrontier/actions/runs/46215866954), Intel Xeon Platinum 8573C, Ubuntu 24.04, GCC 13.3.0. All 540 observations are archived; 294 pass and 246 fail the sufficient unique-neighbor certificate. Rejection does not prove failure of k-wise independence. The aggregate candidate counts agree exactly with the local run. Median evaluation timings for n=32, degree=3/4/5 and r=31 are 1.670 / 2.668 / 2.887 ns per evaluation; these include uncertified candidates and must not be interpreted as certified high-independence hash performance.

| Right-side size | Candidates | Certified | Rejected |
|---|---:|---:|---:|
| n/2 | 180 | 0 | 180 |
| n−1 | 180 | 117 | 63 |
| 2n | 180 | 177 | 3 |

The parameter sweep includes all candidate outcomes, but was expanded after observing the original half-size negative result. These finite counts are exploratory and not a proof of the asymptotic probability bound.

[Raw CSV](../results/v0.27.0-siegel-rank/raw.csv) · [Summary](../results/v0.27.0-siegel-rank/summary.csv) · [Audit](../results/v0.27.0-siegel-rank/audit.json).

![Finite candidate certificate counts](../figures/v0.27.0-siegel-rank-certification.svg)
