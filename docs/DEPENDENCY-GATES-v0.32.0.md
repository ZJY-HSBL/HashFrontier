# Dependency reproduction gates — after v0.32.0

| Dependency | Requirement | Evidence | Gate |
|---|---|---|---|
| Siegel | Ordered rank remapping | v0.27, v0.32 finite | finite mechanism |
| Siegel | Exact bounded-independence arbitrary-range source | v0.32 conditional ideal coefficients | finite mechanism; entropy premise |
| Siegel | Product peel transfer and GF(2) | v0.30 finite proof and exact controls | finite mechanism |
| Siegel | Auxiliary random table | v0.31 finite polynomial source | finite mechanism |
| Siegel | Theorem 4 sufficient parameters, compact construction and RAM bound | v0.31 grid, no admissible row in modeled 256 GiB budget | BLOCKED for tested direct construction |
| DMPP06 | Transformations 1–4, three-tier routing | v0.19–24 finite implementations | partial |
| DMPP06 | Required high-independence family, compact packed dictionary and third tier | replacement / missing | BLOCKED |
| Partner Hashing | Section 3 encoding and batch operations | v0.14–18 conditional subroutines | partial |
| Partner Hashing | Implicit retrieval, Section 4 table, Section 5 growth | missing | BLOCKED |
| Unified L3 | Fixed hardware and equivalent trace | frozen protocol, no eligible host | BLOCKED |

Decision: after validating this finite rank-source mechanism, do not repeat compressed graph sweeps solely to increase counts. Next inspect the paper's actual Section 4/5 interfaces and alternative cited constructions only if allowed by the original proof; otherwise retain partial status, develop independent faithful components, and prioritize other eligible 2025–2026 papers. No synthetic HF-Score.
