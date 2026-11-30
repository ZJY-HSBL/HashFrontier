# Siegel finite product order-four certificate — v0.30.0 candidate

Status: cloud validation and archival completed successfully. The source experiment commit is recorded in environment.txt.

Source: Alan Siegel, [author manuscript](https://cs.nyu.edu/~siegel/FASTH.pdf), §2.2, printed pp. 26–27, Definition 6 and Lemma 5 (manuscript numbering; published numbering may differ). The product adjacency is the Cartesian product of the two component neighbor sets.

For any nonempty set of at most four product keys, project onto distinct first coordinates. A locally peelable first graph yields a uniquely incident output p and first coordinate x. Restrict the second coordinates to the fiber x. The second graph yields a uniquely incident output q. The pair (p,q) is unique among the product keys. Repeating gives a peeling order. This proves transfer for all sets, not just sampled ones. Conversely, a failing base subset embeds in the square by fixing a second coordinate with a nonempty neighborhood. For GF(2), independence of each projected set allows a linear functional isolating one first-coordinate row; applying it to a supposed zero sum of tensors yields a nonempty zero sum of second-coordinate rows, impossible. The converse follows by the same fixed-coordinate embedding. These arguments concern exact finite incidence structure and ideal independent table words, not PRNG independence.

Local expansion at the same threshold need not transfer. Example: rows {0,1,2} and {0,1,3}; the four product keys cover 16 outputs, not strictly more than 4*9/2=18, even though they are peelable. This counterexample is in the regression suite, together with a deterministic four-row positive control having overlapping neighborhoods and private outputs.

Matrix: 48 small near/equal-size cases (n=4/6/8, r=n-1/n, d=2/3, seeds 1..4); 24 additional noncompressed controls (r=2n, same n/d/seeds); 540 large base cases matching v0.29.0. All candidates retained. Every small product subset through order four is enumerated with separate expansion, peel and GF(2) counters. Large cases certify the base exhaustively, transfer peel/GF(2) via the proof, and verify 512 deterministic sampled peeling sequences when base peelability passes. Failed base witnesses are embedded and verified in the actual product. Large-product local expansion is not measured. Product adjacency is materialized only for audit; no asymptotic space/time claim, no new hashing algorithm, no HF-Score.

Run: `c++ -std=c++20 -O2 -Iinclude src/siegel_product_audit.cpp -o /tmp/hf-product`; `/tmp/hf-product --test`; `/tmp/hf-product | tail -n +2 > raw.csv`; `python3 scripts/report_siegel_product_v030.py raw.csv evidence`.

## Verified results

[Independent cloud run 46383665899](https://github.com/ZJY-HSBL/HashFrontier/actions/runs/46383665899) succeeded on Intel Xeon 6975P-C / Ubuntu 24.04. 612/612 candidates passed the complete evidence audit; all candidate failures are retained. The C++ structural regression passed natively and with ASan/UBSan (sanitizers run the regression, not the entire matrix).

| Group | Candidates | Base four-wise peelable | Base four-wise GF(2) independent | Product exact subsets | Product expansion pass |
|---|---:|---:|---:|---:|---:|
| Noncompressed controls | 24 | 16 | 16 | 5,986,776 | 7 |
| Near/equal-size small graphs | 48 | 0 | 2 | 11,973,552 | 0 |
| v0.29 large-base matrix | 540 | 174 | 228 | Not enumerated | Not checked |

Across all groups, 17,960,328 product subsets were enumerated; 97,280 deterministic sampled peeling sequences passed. For the 540 large cases, 10,244,520 base subsets were audited, and order-four product peelability/GF(2) certificates follow from the proved finite transfer, not from product enumeration. Failed base witnesses embed into the product. Exact small cases agree with both transfer directions. Product local expansion at the original threshold does not necessarily transfer; a deterministic rectangle counterexample and a positive overlapping-row control are in the regression.

Source: Siegel manuscript Definition 6, Lemma 5, §2.2, pp. 26–27. The theorem's asymptotic parameters, high-independence seed source, compact graph construction and DMPP06 / Partner Hashing are NOT completed. No new hash algorithm, performance claims or HF-Score.

[Report](https://github.com/ZJY-HSBL/HashFrontier/blob/main/docs/SIEGEL-2004-PRODUCT-CERTIFICATE-v0.30.0.md) · [Raw](https://github.com/ZJY-HSBL/HashFrontier/blob/main/results/v0.30.0-siegel-product/raw.csv) · [Audit](https://github.com/ZJY-HSBL/HashFrontier/blob/main/results/v0.30.0-siegel-product/audit.json)

![Verified finite product certificates](https://github.com/ZJY-HSBL/HashFrontier/blob/main/figures/v0.30.0-siegel-product-certificate.svg)
