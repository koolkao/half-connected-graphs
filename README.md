# Graphs with exactly half of their spanning subgraphs connected

Preliminary partial results (v0.1.0, 28 Nov 2026) on MathOverflow question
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
- **Computations.** The asker's counts 1, 1, 0, 0, 0, 1, 1, 2, 12 for n = 2, ..., 10 are confirmed (all 18 graphs in
  `data/half_n_le_10.g6`), and n = 11 is realised: 18 non-isomorphic half graphs on 11 vertices with a vertex of
  degree 2 (`data/half_n11_deg2.g6`).

Reproduce: `sh code/verify.sh` (re-checks every listed graph with two independent counters); the search commands
are in the script's comments (nauty `geng`, `labelg`).

Status: preliminary. Referees: Fable 5.2, fresh context, verdict CORRECT with minor fixes; Gemini 4 Neon, verdict
FIXABLE (minor: one false side remark, two proof gaps in Corollary 3(c), wording); all fixes applied (reports in
`reviews/`). Theorem 2's second-moment form was suggested by that referee and checked by us. Text and code written by
Claude Code agents directed by the author, who is responsible for the work.

License: Apache-2.0.
