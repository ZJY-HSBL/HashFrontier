# Siegel finite local-expansion audit (v0.29.0)

Source: Alan Siegel, https://cs.nyu.edu/~siegel/FASTH.pdf , Definition 5, Lemmas 3–4 (printed pages 22–23). Local expansion requires |N(S)| > |S|d/2 for 2 <= |S| <= k. For uniform degree d, this implies a unique neighbor by counting incidences. For XOR of ideal independent table bits, all subsets of up to k are jointly uniform iff no nonempty subset of up to k rows XORs to zero (GF(2) row independence); unique-neighbor is sufficient but not necessary. The code separately enumerates these three predicates. When r <= 2d, local expansion for k=4 is impossible regardless of the random source. This does not establish impossibility of unique-neighbor or XOR independence. The small graph parameters do not claim to satisfy Lemma 4's sufficient asymptotic parameter inequality. The source PDF text was accessible; page screenshot retrieval failed.

Matrix: n=16/24/32, right=n/2, 3n/4, n-1, degree=3/4/5, seeds 1..20, 540 candidates; all outcomes retained. Explicit bitmask audit exhausts every subset up to k=4 (no early stop). For each peel-certified compressed base, its square product is checked for distinct neighbor sets for every pair and all rows' nonempty distinct adjacency. This is a pair certificate, NOT an exhaustive k=4 product check. The original rank generator remains a seeded finite PRNG; no Siegel asymptotic implementation or timing comparison claimed. No HF-Score. 

Run: c++ -std=c++20 -O2 -Iinclude src/siegel_expander_audit.cpp -o /tmp/expander; /tmp/expander --test; /tmp/expander > /tmp/raw.csv; python3 scripts/report_siegel_expander_v029.py /tmp/raw.csv /tmp/report.

## Independently verified cloud results

[Cloud run 46217005303](https://github.com/ZJY-HSBL/HashFrontier/actions/runs/46217005303) completed all 540 candidates. AMD EPYC 9V74, Ubuntu 24.04, GCC 13.3.0. Regression enumerated 1,536,678 subsets; ASan/UBSan passed. Actual full candidate audit enumerated 10,244,520 subsets with no early exit.

| Right size | Candidates | Local expansion | Unique neighbor | GF(2) independence | Structurally impossible local expansion |
|---|---:|---:|---:|---:|---:|
| n/2 | 180 | 0 | 0 | 4 | 40 |
| 3n/4 | 180 | 0 | 57 | 82 | 0 |
| n-1 | 180 | 11 | 117 | 142 | 0 |

Local expansion implies the unique-neighbor condition; the latter implies GF(2) independence. The reverse implications do not hold. A failed sufficient certificate is not a failed exact independence test. Four half-size graphs passed the GF(2) test, but none passed the original local-expander/peelable tests. 174 compressed peel-certified base graphs were squared and checked for distinct product adjacency for every pair, totaling 58,525,184 row and pair checks. These are **pair checks, not exhaustive order-four certificates of the product**. The finite structural audit does not establish efficient large-scale construction, exact independent PRNG outputs, or asymptotic guarantees. No new hashing algorithm is proposed.

[Raw](../results/v0.29.0-siegel-expander/raw.csv) · [Summary](../results/v0.29.0-siegel-expander/summary.csv) · [Audit](../results/v0.29.0-siegel-expander/audit.json) · [Environment](../results/v0.29.0-siegel-expander/environment.txt)

![Finite graph certificate hierarchy](../figures/v0.29.0-siegel-expander-certificate.svg)
