# Graphs with exactly half of their spanning subgraphs connected

Preliminary partial results (v0.2.0, 28 Nov 2026; v0.1.0 is doi:10.5281/zenodo.24638297) on MathOverflow question
[516850](https://mathoverflow.net/questions/516850): *are there infinitely many n for which some simple graph on n
vertices has exactly half of its spanning subgraphs connected?* Call such a graph a **half graph**
(R(G) = P(G_{1/2} connected) = 1/2). The question itself remains open.

Results (proofs in [NOTE.md](NOTE.md)):

- **Theorem 1.** A half graph is K_2 or 2-connected.
- **Theorem 2.** Every half graph satisfies Σ_v 2^{-deg v} ≤ 5/4.
- **Corollary 3.** A half graph on n vertices has average degree ≥ log2 n − log2(5/4) and at least (n/2) log2(4n/5)
  edges; with maximum degree Δ it has n ≤ (5/4)·2^Δ; if k-degenerate, n < (5/4)·4^k; if planar, n ≤ 79. Every proper
  minor-closed class contains only finitely many half graphs; by the average-degree bound, an infinite family needs
  unbounded average degree.
- **Proposition 5.** Iterating a fixed edge substitution (a self-similar two-terminal gadget) yields only finitely
  many half graphs: its transfer matrix has spectral radius < 1.
- **Proposition 6 (v0.2.0).** For connected G, N(G) is odd iff G is bipartite; so half graphs with n ≥ 3 are not bipartite.
- **Lemma 7 (v0.2.0).** In a half graph with n ≥ 4 no two degree-2 vertices are adjacent.
- **Theorem 2' (v0.2.0, Janson).** For n ≥ 2, R(G) ≤ exp(−μ + λ), μ = Σ_v 2^{-deg v}, λ = Σ_{uv∈E} 2^{1−deg u−deg v}.
  With Lemma 7 this gives λ ≤ (3/8)μ, so every half graph has μ ≤ (8/5) ln 2 < 1.1091 (improving Theorem 2; average
  degree ≥ log2 n − 0.15, planar half graphs have n ≤ 70); with minimum degree δ ≥ 3, μ ≤ ln 2/(1 − δ2^{−δ}) → ln 2.
- **Computations.** The asker's counts 1, 1, 0, 0, 0, 1, 1, 2, 12 for n = 2, ..., 10 are confirmed (all 18 graphs in
  `data/half_n_le_10.g6`). **n = 11 is complete: exactly 61 half graphs** — 18 with a vertex of degree 2
  (`data/half_n11_deg2.g6`) and 43 with minimum degree ≥ 3 (`data/half_n11_mindeg3.g6`, from all 577,050,233
  candidates). n = 12 is realised (`data/half_n12_example.g6`). A "random integer" heuristic count grows
  super-exponentially (`data/heuristic_counts.txt`).

Reproduce: `sh code/verify.sh` (re-checks every listed graph with independent counters; about 15 minutes, mostly
`brute.c` on the 12-vertex example); the search commands
are in the script's comments (nauty `geng`, `labelg`).

Status: preliminary. Referees are AI models run in a fresh context. v0.2.0 additions: Fable 5.2, ACCEPT WITH MINOR
CORRECTIONS (`reviews/fable-2.md`), and Gemini 4 Neon on the whole v0.2.0 delta, FIXABLE
(`reviews/gemini-4-neon-2.md`; it also supplied the sharper bound λ ≤ (3/8)μ); all fixes applied. v0.1.0 referees: Fable 5.2, fresh context, verdict CORRECT with minor fixes; Gemini 4 Neon, verdict
FIXABLE (minor: one false side remark, two proof gaps in Corollary 3(c), wording); all fixes applied (reports in
`reviews/`). Theorem 2's second-moment form was suggested by that referee and checked by us. Text and code written by
Claude Code agents directed by the author, who is responsible for the work.

License: Apache-2.0.
