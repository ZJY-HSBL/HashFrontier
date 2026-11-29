# v0.27.0 — finite Siegel rank remapping

- Implements the adaptive distinct-neighbor rank mapping after Theorem 4; finite seeded PRNG source, not the theorem's high-independence source.
- Independent [cloud experiment](https://github.com/ZJY-HSBL/HashFrontier/actions/runs/46215866954): 540/540 candidate observations; 294 certified, 246 rejected; 6,603,616 subset visits; complete positive and negative evidence.
- r=n/2: 0/180, r=n−1: 117/180, r=2n: 177/180.
- C++ exact rank and witness checks, sanitizers and CSV audits passed on the dedicated experiment run. Raw data, provenance, audit and figure attached.
- Not full Theorem 4, DMPP06, or Partner Hashing. No HF-Score.
