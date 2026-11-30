# Siegel finite product order-four certificate — v0.30.0 candidate

Status: implementation submitted for cloud validation; no measured result is claimed until the workflow succeeds. v0.29.0 remains the released baseline.

Source: Alan Siegel, [author manuscript](https://cs.nyu.edu/~siegel/FASTH.pdf), §2.2, printed pp. 26–27, Definition 6 and Lemma 5 (manuscript numbering; published numbering may differ). The product adjacency is the Cartesian product of the two component neighbor sets.

For any nonempty set of at most four product keys, project onto distinct first coordinates. A locally peelable first graph yields a uniquely incident output p and first coordinate x. Restrict the second coordinates to the fiber x. The second graph yields a uniquely incident output q. The pair (p,q) is unique among the product keys. Repeating gives a peeling order. This proves transfer for all sets, not just sampled ones. Conversely, a failing base subset embeds in the square by fixing a second coordinate with a nonempty neighborhood. For GF(2), independence of each projected set allows a linear functional isolating one first-coordinate row; applying it to a supposed zero sum of tensors yields a nonempty zero sum of second-coordinate rows, impossible. The converse follows by the same fixed-coordinate embedding. These arguments concern exact finite incidence structure and ideal independent table words, not PRNG independence.

Local expansion at the same threshold need not transfer. Example: rows {0,1,2} and {0,1,3}; the four product keys cover 16 outputs, not strictly more than 4*9/2=18, even though they are peelable. This counterexample is in the regression suite.

Matrix: 48 small exact cases (n=4/6/8, r=n-1/n, d=2/3, seeds 1..4); 540 large base cases matching v0.29.0. All candidates retained. Every small product subset through order four is enumerated with separate expansion, peel and GF(2) counters. Large cases certify the base exhaustively, transfer peel/GF(2) via the proof, and verify 512 deterministic sampled peeling sequences when base peelability passes. Failed base witnesses are embedded and verified in the actual product. Large-product local expansion is not measured. Product adjacency is materialized only for audit; no asymptotic space/time claim, no new hashing algorithm, no HF-Score.

Run: `c++ -std=c++20 -O2 -Iinclude src/siegel_product_audit.cpp -o /tmp/hf-product`; `/tmp/hf-product --test`; `/tmp/hf-product | tail -n +2 > raw.csv`; `python3 scripts/report_siegel_product_v030.py raw.csv evidence`.
