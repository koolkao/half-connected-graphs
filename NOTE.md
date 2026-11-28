# Graphs with exactly half of their spanning subgraphs connected: necessary conditions and small cases

*Preliminary note (v0.1.0, 28 Nov 2026). Partial results on MathOverflow question 516850; the question itself
(are there infinitely many such n?) remains open.*

**Question** (MathOverflow 516850, 12 Nov 2026). Are there infinitely many n for which some simple graph on n
vertices has exactly half of its spanning subgraphs connected? The asker found examples for n = 2, 3, 7, 8, 9 and,
by a pruned exhaustive search, the counts 1, 1, 0, 0, 0, 1, 1, 2, 12 up to isomorphism for n = 2, ..., 10.

**Summary of results.**
1. A half graph is K_2 or 2-connected (Theorem 1).
2. If G is a half graph then sum_v 2^{-deg v} <= 5/4 (Theorem 2). Hence the average degree is at least
   log2 n - log2(5/4), there are at least (n/2) log2(4n/5) edges, and a half graph of maximum degree Δ, or of
   degeneracy k, or planar, has at most (5/4) 2^Δ, fewer than (5/4) 4^k, or at most 79 vertices. Every proper
   minor-closed class contains only finitely many half graphs, and (by the average-degree bound) an infinite family
   must have average degree tending to infinity. (This is about the right size: heuristically half graphs have Σ_v 2^{-deg v} ≈ ln 2.)
3. Iterating one fixed edge substitution can never produce infinitely many half graphs (Proposition 5).
4. Exact computations confirm the asker's counts for n <= 10 (12 half graphs on 10 vertices, listed) and give
   18 non-isomorphic half graphs on 11 vertices that have a vertex of degree 2 (so n = 11 is also realised).

**Notation.** G = (V, E) is a simple graph with n = |V| and m = |E|. A spanning subgraph is (V, F) with F ⊆ E.
N(G) is the number of F for which (V, F) is connected, and R(G) = N(G)/2^m = P(G_{1/2} is connected), where
G_{1/2} keeps each edge independently with probability 1/2. Convention: R(K_1) = 1. G is a *half graph* if n >= 2
and R(G) = 1/2, i.e. N(G) = 2^{m-1}. deg v is the degree of v. Multigraphs (from contractions) keep parallel edges
as independent edges.

## 1. Blocks

**Theorem 1.** A half graph is K_2 or 2-connected.

*Proof.* A half graph is connected (otherwise N(G) = 0), so it has an edge. Let B_1, ..., B_r (r >= 1) be its blocks
(maximal 2-connected subgraphs and bridges), with m_i >= 1 edges each. Every edge lies in exactly one block, and an
edge set F connects V if and only if F ∩ E(B_i) connects V(B_i) for every i (block-cut tree). Hence
N(G) = prod_i N(B_i), where each N(B_i) >= 1 since blocks are connected. As the product is 2^{m-1}, every N(B_i) is a
power of 2, say 2^{a_i}, and N(B_i) < 2^{m_i} because the empty set does not connect the >= 2 vertices of B_i; so
a_i <= m_i - 1. Summing, m - 1 = sum_i a_i <= sum_i (m_i - 1) = m - r, so r = 1. ∎

## 2. Isolated vertices

For v ∈ V let A_v be the event that v is isolated in G_{1/2}; P(A_v) = 2^{-deg v}. Let X = sum_v 1[A_v] and
μ = E X = sum_v 2^{-deg v}. If G is connected and n >= 2, no vertex can be isolated in a connected spanning
subgraph, so R(G) <= P(X = 0).

**Theorem 2.** If n >= 2 and R(G) >= 1/2, then μ = sum_v 2^{-deg v} <= 5/4.

*Proof.* G is connected, so every degree is at least 1 and 1/2 >= 1 - R(G) >= P(X > 0). For u ≠ v the events A_u,
A_v depend on the edges at u and at v; these edge sets are disjoint unless uv ∈ E, when they share one edge. So
P(A_u ∩ A_v) = 2^{-deg u - deg v} if uv ∉ E and 2 · 2^{-deg u - deg v} if uv ∈ E. Therefore
  E X^2 = μ + sum_{u≠v} 2^{-deg u - deg v} + sum_{(u,v): uv∈E} 2^{-deg u - deg v}
        <= μ + (μ^2 - sum_u 4^{-deg u}) + sum_{(u,v): uv∈E} (4^{-deg u} + 4^{-deg v})/2
        =  μ + μ^2 + sum_u (deg u - 1) 4^{-deg u},
where the last two sums run over ordered pairs of adjacent vertices (each u occurs in deg u of them in each slot).
Since (d - 1) 2^{-d} <= 1/4 for every integer d >= 1, sum_u (deg u - 1) 4^{-deg u} <= μ/4, so E X^2 <= μ^2 + 5μ/4.
By the second moment (Cauchy–Schwarz) inequality, P(X > 0) >= (E X)^2 / E X^2 >= μ/(μ + 5/4). Combining,
μ/(μ + 5/4) <= 1/2, i.e. μ <= 5/4. ∎

**Corollary 3.** Let G be a half graph on n vertices with average degree d̄ = 2m/n and maximum degree Δ. Then
(a) n 2^{-d̄} <= 5/4, i.e. d̄ >= log2 n - log2(5/4) and m >= (n/2) log2(4n/5);
(b) n <= (5/4) 2^Δ;
(c) if G is k-degenerate (k >= 1) then n < (5/4) 4^k; if G is planar then n <= 79;
(d) every proper minor-closed class of graphs contains only finitely many half graphs, and any infinite set of half
graphs contains graphs of arbitrarily large average degree (indeed d̄ >= log2 n - 0.33).

*Proof.* (a) t ↦ 2^{-t} is convex, so by Jensen n 2^{-d̄} <= sum_v 2^{-deg v} <= 5/4. (b) d̄ <= Δ. (c) A k-degenerate
graph has m <= k(n-1) < kn (in a degeneracy ordering the last vertex has no later neighbours), so d̄ < 2k; planar graphs have m <= 3n - 6 < 3n for n >= 3 (Euler; m <= 1 for n = 2), so d̄ < 6, so n < (5/4) · 64 = 80.
(d) Proper minor-closed classes have bounded degeneracy (Mader); there are finitely many graphs of each order. ∎

*Remarks.* (1) Theorem 2 is sharp up to the constant: if the disconnection of G_{1/2} is dominated by isolated
vertices and these are nearly independent, then R(G) ≈ e^{-μ}, so half graphs are expected with μ ≈ ln 2 ≈ 0.69.
For the known half graphs with n = 7, ..., 11, μ ranges over 0.5625–0.6172, and among all connected graphs with
3 <= n <= 8 and R(G) >= 1/2 the largest μ is 3/4 (the triangle; K_2 has μ = 1) (`mucheck.c`), so the constant 5/4 is not optimal. (2) A weaker version with the same shape follows
from the classical edge-disjoint-cut bound of network reliability (Colbourn, *The Combinatorics of Network
Reliability*, 1987): for an independent set I, R(G) <= prod_{v ∈ I} (1 - 2^{-deg v}); with the Caro–Wei inequality
this gives sum_v 2^{-deg v}/(deg v + 1) <= ln 2. The second-moment form above was suggested by the referee (Fable)
and checked by us.

## 3. Two-terminal calculus

A *network* (H; s, t) is a graph H with two distinct terminals. Its *type* is τ(H) = (c, b), where c = R(H) and b is
the probability that H_{1/2} has exactly two components, one containing s and the other containing t. Put f = c + b.

**Lemma 4 (substitution).** Let L be a graph with an edge e = uv, and let L[e ← H] be L - e together with a disjoint
copy of H, with s identified with u and t with v. (L[e ← H] is simple when L and H are, even if st ∈ E(H).) Then
  R(L[e ← H]) = c · R(L/e) + b · R(L - e),
where L/e is a multigraph (R(K_1) = 1).

*Proof.* Condition on the kept edge set F_H of the copy of H, which is independent of the other edges. If F_H
connects V(H) (probability c), connectivity of the whole is that of L/e. If F_H has exactly two components containing
s and t (probability b), it is that of L - e. Otherwise some component of F_H contains neither s nor t; it consists
of interior vertices of H and is a component of the whole subgraph, which is therefore disconnected. ∎

The same conditioning, applied to the event "exactly two components separating two given terminals of the big
graph", shows that the type of a network built from H by substitution is a linear function of τ(H).

**Consequences.** (i) Gluing networks H_1, H_2 at both terminals (parallel connection) gives type
(f_1 f_2 - b_1 b_2, b_1 b_2) (for the multigraph, if both contain st). (ii) If G_1, G_2 are half graphs and
s_i ≠ t_i are vertices of G_i such that at most one of s_1 t_1, s_2 t_2 is an edge (so the result is simple), then
identifying s_1 = s_2 and t_1 = t_2 gives a half graph iff b(G_1; s_1, t_1) + b(G_2; s_2, t_2) = 1/2.
(iii) If w has exactly two neighbours s, t, then R(G) = (3/4) c + (1/4) b with (c, b) = τ(G - w; s, t); so G is a
half graph iff 3c + b = 2. (iv) If G_1 is a half graph with edge e and c_1 = R(G_1 - e), then R(G_1/e) = 1 - c_1
(from R(G_1) = (R(G_1/e) + R(G_1 - e))/2), and G_1[e ← H] is a half graph iff (2c - 1)(1 - c_1) = (1 - 2b) c_1.

**Proposition 5 (iterated substitution contracts).** Let K be a network with |V(K)| >= 3, terminals s, t, and a
hole edge e'. Put M_K = [[c(K/e'), c(K - e')], [b(K/e'), b(K - e')]] (types with respect to s, t; b(K/e') = 0 if e'
joins s and t). Then τ(K[e' ← H]) = M_K τ(H) for every network H, and the spectral radius of M_K is < 1. Hence for any
graph L with edge e and any network T, with K^{(0)} = T and K^{(i+1)} = K[e' ← K^{(i)}],
R(L[e ← K^{(i)}]) <= c_i + b_i = O(r^i) for every r > ρ(M_K); only finitely many of these graphs are half graphs.

*Proof.* The formula is the conditioning argument of Lemma 4 applied to both coordinates. Write M = (M_ij) >= 0.
M_12 + M_22 < 1 since the empty edge set of K - e' leaves at least 3 components; M_11 < 1 since K/e' has at least 2
vertices; M_21 <= 1 - M_11 since the two events are disjoint. With p(λ) = (λ - M_11)(λ - M_22) - M_12 M_21:
if M_21 > 0 then M_12 M_21 < (1 - M_22)(1 - M_11), and if M_21 = 0 then p(1) = (1 - M_11)(1 - M_22); so p(1) > 0
either way. The roots of p are real (discriminant (M_11 - M_22)^2 + 4 M_12 M_21 >= 0) and their sum (the trace) lies in
[0, 2); since p(1) > 0 and the trace is < 2, both roots are < 1, and since the trace is >= 0 the larger root is at least
the absolute value of the smaller, so the larger one is ρ(M) < 1. Finally R(L[e ← H]) <= c + b by Lemma 4. ∎

(Corollary 3(a) already rules out every such family with |V(K)| >= 3: the average degree stays bounded while n → ∞.)

## 4. Computations

All counts are exact (128-bit integers); code in `code/`.

- `half.c`: N(G) by the subset recursion N(S) = 2^{e(S)} - sum_{v ∈ T ⊊ S} N(T) 2^{e(S∖T)} (v = min S), O(3^n).
  `brute.c` (C) and `brute.py` (Python) re-check every hit independently by looping over all 2^m edge subsets with
  union–find.
- By Theorem 1 the search runs over 2-connected graphs (nauty `geng -C`; n = 2 handled by hand: K_2).
  Half graphs up to isomorphism, n = 2, ..., 10: **1, 1, 0, 0, 0, 1, 1, 2, 12**, agreeing with the asker.
  The 18 graphs for n <= 10 are listed in `data/half_n<=10.g6`; all 12 for n = 10 re-checked by `brute.c`.
- n = 11: by Consequence (iii), 3c + b = 2 with c + b <= 1 forces c >= 1/2 > 0, so G - w is connected; hence every connected 10-vertex graph (geng -c 10) and every vertex pair (s, t) with
  3c + b = 2 (`t2.c`) gives a half graph on 11 vertices with a degree-2 vertex. There are 18 such graphs up to
  isomorphism (`data/half_n11_deg2.g6`), all confirmed by `half.c` and `brute.c`. (Graphs on 11 vertices without a
  vertex of degree 2 were not searched.)
- Constructions tried without new hits: ratio matching (Consequence (iv)) of all 848 edge-contexts of the known
  half graphs (n <= 11) against all networks on <= 10 vertices (`match.c`) — only the triangle context (ratio 1/3),
  i.e. Consequence (iii), occurs; edge-toggle neighbourhoods (radius 3) of the 18 graphs for 11-vertex networks with
  3c + b = 2 (`nbr.c`) — none; threshold graphs, 4 <= n <= 14 — none; gadgets with ρ(M_K) = 1, |V(K)| <= 7 — none
  (as Proposition 5 predicts).

## 5. What remains open

The question itself. Corollary 3 shows that any infinite family must be dense in the sense d̄ ≥ log2 n - 0.33, and
Proposition 5 shows that self-similar edge-substitution families fail; on the other hand the counts 1, 1, 2, 12, ≥ 18
for n = 7, ..., 11 and the heuristic in Remark (1) suggest that half graphs exist for every n >= 7.

*Authorship.* Text and code written by Claude Code agents directed by the author, who is responsible for the work.
Referee: Fable 5.2 (fresh context), verdict CORRECT with minor fixes (applied).
