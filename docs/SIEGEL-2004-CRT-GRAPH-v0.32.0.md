# Siegel finite prime-power CRT rank source (v0.32.0)

Source: [author manuscript](https://cs.nyu.edu/~siegel/FASTH.pdf), printed pp. 30–31 (page images inspected). The paper suggests prime-power factoring and CRT for arbitrary ranges, then independently generated rank functions and adaptive exclusion of prior neighbors. For a rank range m=product p^a, use GF(p^e), e>=a with p^e>=number of keys. A degree <t polynomial with independent uniform coefficients evaluates jointly uniformly on up to t distinct field points. Project the field's base-p representation to its low a digits (balanced p^(e-a)-to-one map); combine residues modulo coprime p^a by CRT. Use independent coefficient sets for factors and columns. For any <=t distinct keys, ordered neighbor tuples are independent uniform draws without replacement: rank remapping is a bijection for each prefix. Field projection extends the manuscript's prime-power idea to domains larger than a factor. It is a finite implementation detail, not a new hash algorithm. CRT is deliberately enumerated as a small-range oracle. No rejection, modulo bias, or independence claim for MT fixture seeds.

Tests: exhaustive joint histograms for m=6 on three keys with t=2, and all 36 ordered-neighbor pairs for two keys, r=3,d=2; balanced projections for m<=32 and field inverses. Experiment: 540 candidates each for t=4 and t=min(n,4d) (the square-product requirement with kappa=4, saturated at the finite domain). n=16/24/32, r=n/2,3n/4,n-1, d=3/4/5, seeds 1..20. Exact every subset through four, retain failed graphs. Coefficient bit counts are packed fixed-width payload, not entropy or process memory; use explicit independently uniform field coefficients in the mathematical model, not a short PRNG seed. Not the asymptotic Theorem 4, not DMPP06 or Partner Hashing, no HF-Score.

## Verified results

[Independent cloud run 46386009124](https://github.com/ZJY-HSBL/HashFrontier/actions/runs/46386009124) succeeded. 1,080 graph fixtures, 20,489,040 exact base subsets through order four, 551 exact joint-law/projection histogram bins, native and ASan/UBSan regression. The first run [46385922444](https://github.com/ZJY-HSBL/HashFrontier/actions/runs/46385922444) failed due to a Python CSV string/integer aggregation error; corrected and rerun, not counted as successful evidence.

| Source order | Right size | Candidates | Expansion pass | Peel pass | GF(2) pass |
|---|---|---:|---:|---:|---:|
| 4 | n/2 | 180 | 0 | 0 | 10 |
| 4 | 3n/4 | 180 | 0 | 54 | 85 |
| 4 | n-1 | 180 | 14 | 133 | 152 |
| min(n,4d) | n/2 | 180 | 0 | 0 | 8 |
| min(n,4d) | 3n/4 | 180 | 0 | 53 | 93 |
| min(n,4d) | n-1 | 180 | 10 | 130 | 147 |

No half-sized graph passed peelability. The tested higher order did not demonstrate improved certification. Ideal independent field coefficients are required; the experiment uses reproducible MT fixtures. No asymptotic construction or time-space guarantee, and no completed DMPP06 or Partner Hashing. Packed coefficient bits are a payload model, not entropy or RSS. The dependency-gate table records the blockers. No HF-Score. Stop repeating equivalent compressed-graph sweeps.

[Raw](https://github.com/ZJY-HSBL/HashFrontier/blob/main/results/v0.32.0-siegel-crt/raw.csv) · [Audit](https://github.com/ZJY-HSBL/HashFrontier/blob/main/results/v0.32.0-siegel-crt/audit.json) · [Gates](https://github.com/ZJY-HSBL/HashFrontier/blob/main/docs/DEPENDENCY-GATES-v0.32.0.md)

![Finite CRT graph audit](https://github.com/ZJY-HSBL/HashFrontier/blob/main/figures/v0.32.0-siegel-crt-certificate.svg)
