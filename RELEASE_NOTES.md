# v0.30.0 — Siegel finite order-four product certification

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
