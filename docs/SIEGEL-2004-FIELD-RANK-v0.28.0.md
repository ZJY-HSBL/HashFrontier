# Finite polynomial rank-source diagnostic (v0.28.0)

The previous finite rank-remap graph used sequential MT draws. This experiment implements independent coefficient vectors of degree 3 over prime GF(257), one per edge ordinal and retry, with rejection of values outside the largest multiple of the rank range. Conditional on ideal independent uniform coefficients, evaluations at up to four distinct keys are independent uniform field values (Vandermonde invertibility); independent retries preserve unbiased ranks conditional on success. The seeded MT coefficient generator is for reproducibility, not a mathematical independence guarantee. Eight retries are allowed; exhaustion fails the run explicitly. Both versions retain explicit adjacency. The paper's full sublinear-space, high-independence construction and DMPP06/Partner Hashing remain unfinished. This is a diagnostic, not a claimed implementation of Siegel Theorem 4. Source: https://doi.org/10.1137/S0097539701386216 ; the author PDF could not be retrieved in this iteration. No HF-Score.

Tests enumerate all GF(257) affine coefficient pairs at two inputs and all GF(5) degree-three coefficients at four inputs, verify equal accepted preimage counts for every rank modulus, then validate neighbor distinctness and negative certificate witnesses. Benchmark: 3 domain sizes × 3 right-side ratios × 3 degrees × 10 seeds × 2 generators = 540 rows. Same parameter/seed labels, but different random graphs; not identical graph workloads. Certification failure is retained; it does not prove absence of k-wise independence. Certification timings are early-exit dependent. Explicit storage remains linear in base edges. 

Run: `c++ -std=c++20 -O2 -Iinclude tests/test_siegel_field_rank.cpp -o /tmp/test && /tmp/test`; `c++ -std=c++20 -O3 -Iinclude src/bench_siegel_field_rank.cpp -o /tmp/bench && /tmp/bench > /tmp/raw.csv`; `python3 scripts/report_siegel_field_v028.py /tmp/raw.csv /tmp/report`.

## Verified independent cloud results

[Run 46216204992](https://github.com/ZJY-HSBL/HashFrontier/actions/runs/46216204992) produced all 540 observations and passed the finite-field and graph tests (75,568 checks; 3,354,957 visited subsets) and ASan/UBSan. Intel Xeon 6975P-C, Ubuntu 24.04, GCC 13.3.0.

| Right/left ratio | MT certified / 90 | Field4 certified / 90 | MT median build ns | Field4 median build ns |
|---|---:|---:|---:|---:|
| 1/2 | 0 | 0 | 4011.0 | 5113.5 |
| (n-1)/n | 64 | 62 | 4029.5 | 5437.0 |
| 2 | 89 | 89 | 4035.5 | 5536.0 |

Field4 rejected 1,090 field draws before successful rank generation across 270 graphs; all graphs were generated without exhausting the eight retry limit. The half-sized compression problem remains unresolved. No improvement in certification success is established. The seed source remains pseudorandom, and explicit adjacency remains stored. Results are exploratory, not proof of Siegel's asymptotic construction.

[Raw](../results/v0.28.0-siegel-field/raw.csv) · [Summary](../results/v0.28.0-siegel-field/summary.csv) · [Audit](../results/v0.28.0-siegel-field/audit.json) · [Environment](../results/v0.28.0-siegel-field/environment.txt)

![Finite graph certificates](../figures/v0.28.0-siegel-field-certification.svg)
