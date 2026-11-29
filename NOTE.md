# Graphs with exactly half of their spanning subgraphs connected: necessary conditions and small cases

*Preliminary note (v0.2.0, 28 Nov 2026; v0.1.0: doi:10.5281/zenodo.24638297). Partial results on MathOverflow question 516850; the question itself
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
4. Exact computations confirm the asker's counts for n <= 10 (12 half graphs on 10 vertices, listed) and complete
   n = 11 (v0.2.0): there are exactly **61** half graphs on 11 vertices (by Theorem 1 every degree is >= 2: 18 have a
   vertex of degree 2, 43 have minimum degree >= 3). n = 12 is realised too (an explicit example; v0.2.0).
5. (v0.2.0) For connected G, N(G) is odd iff G is bipartite, so half graphs with n >= 3 are non-bipartite
   (Proposition 6); no two degree-2 vertices of a half graph with n >= 4 are adjacent (Lemma 7); and for n >= 2,
   R(G) <= exp(-μ + λ) with λ = Σ_{uv∈E} 2^{1-deg u-deg v} (Theorem 2', Janson). Hence every half graph has
   μ <= (8/5) ln 2 < 1.1091 (improving the 5/4 of Theorem 2), and a half graph of minimum degree δ >= 3 has
   μ <= ln 2 / (1 - δ 2^{-δ}) (< 1.1091 at δ = 3, tending to ln 2 as δ -> ∞).

**Notation.** G = (V, E) is a simple graph with n = |V| and m = |E|. A spanning subgraph is (V, F) with F ⊆ E.
N(G) is the number of F for which (V, F) is connected, and R(G) = N(G)/2^m = P(G_{1/2} is connected), where
G_{1/2} keeps each edge independently with probability 1/2. Convention: R(K_1) = 1. G is a *half graph* if n >= 2
and R(G) = 1/2, i.e. N(G) = 2^{m-1}. deg v (also written d_v) is the degree of v. Multigraphs (from contractions) keep parallel edges
as independent edges; a loop created by identifying two adjacent vertices may be deleted, as it does not affect
connectivity. r(F) = n - c(F) is the rank of F ⊆ E, where c(F) is the number of components of (V, F).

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
For the 78 known half graphs with n = 7, ..., 12 (the v0.2.0 lists), μ ranges over 0.5625–0.6172, and among all connected graphs with
3 <= n <= 8 and R(G) >= 1/2 the largest μ is 3/4 (the triangle; K_2 has μ = 1) (`mucheck.c`), so the constant 5/4 is not optimal. (2) A weaker version with the same shape follows
from the classical edge-disjoint-cut bound of network reliability (Colbourn, *The Combinatorics of Network
Reliability*, 1987): for an independent set I, R(G) <= prod_{v ∈ I} (1 - 2^{-deg v}); with the Caro–Wei inequality
this gives sum_v 2^{-deg v}/(deg v + 1) <= ln 2. The second-moment form above was suggested by the referee (Fable)
and checked by us.

## 2b. Parity, threads and a Janson bound (v0.2.0)

**Proposition 6 (parity).**
For a connected graph G, N(G) is odd if and only if G is bipartite. Hence a half graph with n >= 3 is not bipartite.

*Proof.* For connected G, N(G) = T_G(1, 2), where T_G(x, y) = Σ_{F ⊆ E} (x-1)^{r(E)-r(F)} (y-1)^{|F|-r(F)} is the
Tutte polynomial: at x = 1 only the F with r(F) = r(E) = n - 1, i.e. the connected spanning subgraphs, contribute, each
with weight 1^{|F|-n+1} = 1. T_G has integer coefficients, so T_G(1, 2) ≡ T_G(-1, 0) (mod 2). The chromatic polynomial
of a connected graph is P(G; k) = (-1)^{n-1} k T_G(1 - k, 0); at k = 2 this gives P(G; 2) = (-1)^{n-1} 2 T_G(-1, 0).
A connected graph has exactly 2 proper 2-colourings if it is bipartite and none otherwise, so T_G(-1, 0) = ±1 or 0
accordingly. If G is a half graph with n >= 3 then m >= 2 (G is connected), so N(G) = 2^{m-1} is even and G is not
bipartite. ∎

(Suggested by the referee Fable; checked on all 853 connected graphs with 7 vertices.)

**Lemma 7 (threads).** Let G be a half graph with n >= 4. Then no two vertices of degree 2 are adjacent.

*Proof.* Suppose u, v are adjacent and d_u = d_v = 2; let x be the other neighbour of u and y the other neighbour of v.
If x = y then x is a cut vertex separating {u, v} from the remaining n - 3 >= 1 vertices, contradicting Theorem 1. So
x ≠ y. Conditioning on the three path edges xu, uv, vy (the argument of Lemma 4 in Section 3) gives
R(G) = (1/8) R((G - u - v)/{x = y}) + (3/8) R(G - u - v) (the identification deletes the loop xy if xy ∈ E;
when n = 4 it leaves K_1, with R = 1): if all three are kept (probability 1/8) connectivity is that of
G - u - v with x, y identified; if exactly one is missing (3/8), u and v hang off x or y and connectivity is that of
G - u - v; if two or more are missing, u, v or {u, v} is cut off. G - u - v has n - 2 >= 2
vertices, so R(G - u - v) < 1. Hence R(G) < 1/8 + 3/8 = 1/2. ∎

More generally (types as in Section 3), a path network with k >= 2 internal vertices, i.e. a path of G whose k
internal vertices have degree 2 in G, has type (2^{-(k+1)}, (k+1) 2^{-(k+1)}) with c + b = (k + 2)/2^{k+1} <= 1/2,
consistent with Lemma 7 (such a path contains two adjacent degree-2 vertices).

**Theorem 2' (Janson bound).** For every graph G with n >= 2,
  R(G) <= exp(-μ + λ),   λ := Σ_{uv ∈ E} 2^{1 - d_u - d_v}.
Consequently every half graph satisfies
  (a) μ - λ <= ln 2;
  (b) if the minimum degree is δ >= 3, then μ <= ln 2 / (1 - δ 2^{-δ}); for δ = 3, 4, 5 this is
      (8/5) ln 2 < 1.1091, (4/3) ln 2 < 0.9242, (32/27) ln 2 < 0.8216, and it tends to ln 2 as δ -> ∞;
  (c) if G is a half graph with n >= 4, then λ <= (3/8) μ and hence μ <= (8/5) ln 2 < 1.1091. As μ = 1 for K_2 and
      μ = 3/4 for K_3, every half graph has μ < 1.1091. (Unlike (a) and (b), part (c) uses Theorem 1 and Lemma 7, so it
      is a statement about half graphs, R(G) = 1/2 exactly, not about all graphs with R(G) >= 1/2.)

*Proof.* Let Ω = E, and let the random set A ⊆ E of deleted edges contain each edge independently with probability
1/2. For v ∈ V let E(v) be the set of edges at v and B_v the event E(v) ⊆ A (v is isolated in G_{1/2}); P(B_v) = 2^{-d_v}. For u ≠ v the sets E(u), E(v)
intersect iff uv ∈ E, and then P(B_u ∧ B_v) = 2^{-(d_u + d_v - 1)}. Janson's inequality (Alon–Spencer, *The
Probabilistic Method*, 3rd ed., Theorem 8.1.1; no bound on P(B_v) is needed for this form) gives P(no B_v occurs) <= exp(-μ + Λ/2), where Λ = sum over ordered pairs
(u, v), u ≠ v, uv ∈ E, of P(B_u ∧ B_v); so Λ/2 = Σ_{uv ∈ E} 2^{1 - d_u - d_v} = λ. If G_{1/2} is connected and
n >= 2, no vertex is isolated, so R(G) <= exp(-μ + λ). For a half graph this reads 1/2 <= exp(-μ + λ),
which is (a).
(b) By the AM–GM inequality 2 · 2^{-d_u} 2^{-d_v} <= 4^{-d_u} + 4^{-d_v}, so λ <= Σ_v d_v 4^{-d_v}
= Σ_v (d_v 2^{-d_v}) 2^{-d_v}. On the integers d >= 1, d ↦ d 2^{-d} is non-increasing, so λ <= δ 2^{-δ} μ,
and (a) gives μ (1 - δ 2^{-δ}) <= ln 2.
(c) A half graph with n >= 4 is 2-connected (Theorem 1), so every degree is at least 2. Let V_2 be the set of its
n_2 vertices of degree 2 and V_3 the rest; by Lemma 7, V_2 is independent, so each of the 2 n_2 edges at V_2 joins
u ∈ V_2 to some v ∈ V_3 and contributes 2^{-1-d_v} to λ. Bounding each edge inside V_3 by AM–GM as in (b),
  λ <= Σ_{v ∈ V_3} [ d_3(v) 4^{-d_v} + d_2(v) 2^{-1-d_v} ] = Σ_{v ∈ V_3} [ d_v 4^{-d_v} + d_2(v) (2^{-1-d_v} - 4^{-d_v}) ],
where d_2(v), d_3(v) count the neighbours of v in V_2, V_3. For d >= 3, d 2^{-d} <= 3/8 and
2^{-1-d} - 4^{-d} = 2^{-d}(1/2 - 2^{-d}) <= 3/64; since Σ_v d_2(v) = 2 n_2,
λ <= (3/8) Σ_{v ∈ V_3} 2^{-d_v} + (3/32) n_2 = (3/8)(μ - n_2/4) + (3/32) n_2 = (3/8) μ. With (a), (5/8) μ <= ln 2. ∎

(Part (c) in this form was suggested by the referee Gemini, replacing the weaker μ <= (8/5) ln 2 + n_2/20 of the
draft; checked by us.)

*Remarks.* (1) Hence Corollary 3 holds with 5/4 replaced by 1.1091: by Jensen as there, every half graph has
average degree at least log2 n - log2(1.1091) > log2 n - 0.15, n <= 1.1091 · 2^Δ for maximum degree Δ, n < 1.1091 · 4^k
if k-degenerate, and n <= 70 if planar (n < 1.1091 · 64). (2) Theorem 2' is an upper bound matching the heuristic
R ≈ e^{-μ} of Section 2, Remark (1), when λ = o(1) (e.g. δ -> ∞ with μ bounded, as λ <= δ 2^{-δ} μ). For all known
half graphs with n >= 4 (n <= 12, the v0.2.0 lists), μ - λ <= 0.573 and μ <= 0.618.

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

All counts are exact integers (128-bit in `half.c`; 64-bit in `census.c`, `netkey.c` and `brute.c`, which is exact since
N(G) <= 2^m and m <= 55 < 64 for every graph they are run on; arbitrary precision in `frontier.py`, `gmatch.py`); code in `code/`.

- `half.c`: N(G) by the subset recursion N(S) = 2^{e(S)} - sum_{v ∈ T ⊊ S} N(T) 2^{e(S∖T)} (v = min S), O(3^n).
  `brute.c` (C) and `brute.py` (Python) re-check every hit independently by looping over all 2^m edge subsets with
  union–find.
- By Theorem 1 the search runs over 2-connected graphs (nauty `geng -C`; n = 2 handled by hand: K_2).
  Half graphs up to isomorphism, n = 2, ..., 10: **1, 1, 0, 0, 0, 1, 1, 2, 12**, agreeing with the asker.
  The 18 graphs for n <= 10 are listed in `data/half_n<=10.g6`; all 12 for n = 10 re-checked by `brute.c`.
- n = 11: by Consequence (iii), 3c + b = 2 with c + b <= 1 forces c >= 1/2 > 0, so G - w is connected; hence every connected 10-vertex graph (geng -c 10) and every vertex pair (s, t) with
  3c + b = 2 (`t2.c`) gives a half graph on 11 vertices with a degree-2 vertex. There are 18 such graphs up to
  isomorphism (`data/half_n11_deg2.g6`), all confirmed by `half.c` and `brute.c`. (v0.2.0) The graphs with minimum degree >= 3 were
  then searched completely: all 577,050,233 2-connected 11-vertex graphs with minimum degree >= 3 (`geng -C -d3 11`,
  split into 60 parts with nauty's res/mod option) by `census.c`: the same subset recursion, with a prefilter. Let
  D = 1 - R(G) = P(G_{1/2} disconnected) and C_S the event that S is a component of G_{1/2}, so
  P(C_S) = N(G[S]) 2^{-e(S)} 2^{-e(S, V∖S)}. Every disconnected graph has a component with at most n/2 vertices, so
  D <= U := Σ_{1 <= |S| <= n/2} P(C_S) (the expected number of such components); for n >= 3 a component with at most 2
  vertices forces disconnection, so by the second Bonferroni inequality D >= L := Σ_{|S| <= 2} P(C_S) -
  Σ_{S, T disjoint, |S|, |T| <= 2} P(C_S ∧ C_T). G is skipped only if U < 1/2 - 10^{-9} or L > 1/2 + 10^{-9}. L and U
  are computed in double precision from exact dyadic terms (a few hundred terms of size <= 1), so the rounding error
  is below 10^{-12} and the margin 10^{-9} makes the skip rigorous. Skipped: 306,320,251 by U, 12,749 by L; the other
  270,717,233 graphs were counted exactly. This gives **43** further half graphs
  (`data/half_n11_mindeg3.g6`, 24 <= m <= 27), so **61** in all on 11 vertices. All 43 are confirmed by the
  independent `frontier.py` (vertex-frontier dynamic programming over set partitions, Python integers; it agrees with
  the subset recursion on all 853 connected 7-vertex graphs) and by `brute.c`; these checks exclude false positives
  only. Completeness rests on `geng`, the prefilter above and `census.c`, which reproduces 1, 1, 2, 12 for
  n = 7, ..., 10 with and without the prefilter.
- n = 12: `t2rand.c` samples random connected 11-vertex graphs and tests 3c + b = 2 at every vertex pair (s, t)
  (Consequence (iii)); it found ``KuX}BEVKci`_`` (m = 30, N = 2^29; `data/half_n12_example.g6`), confirmed by
  `census.c`, `frontier.py` and `brute.c`.
  n = 12 was not searched completely.
- Gluing at two vertices (Section 3; `netkey.c`, `gmatch.py`): a network H glued at (s, t) to a half graph G_2 at a
  pair (s_2, t_2) (not both pairs edges) gives a half graph iff c (1 + 2 b_2) = 1 - b, i.e. (1 - b)/c = 1 + 2 b_2 for
  connected H (c > 0; for disconnected H with >= 3 vertices, c + b < 1 rules it out). Matching all connected networks
  on <= 10 vertices against all pairs of the half graphs with 3 <= n <= 11 (v0.1 list; K_2 excluded, since gluing
  G - e to K_2 just restores e) and of the n = 12 example only matched G_2 = K_3, i.e. the case of Consequence (iii)
  in which the two neighbours of the degree-2 vertex are adjacent.
- Constructions tried without new hits: ratio matching (Consequence (iv)) of all 848 edge-contexts of the known
  half graphs (n <= 11, v0.1 list) against all networks on <= 10 vertices (`match.c`) — only the triangle context (ratio 1/3),
  i.e. Consequence (iii), occurs; edge-toggle neighbourhoods (radius 3) of the 18 graphs for 11-vertex networks with
  3c + b = 2 (`nbr.c`) — none; threshold graphs, 4 <= n <= 14 — none; gadgets with ρ(M_K) = 1, |V(K)| <= 7 — none
  (as Proposition 5 predicts).

- Heuristic (`heur.c`, `data/heuristic_counts.txt`): if N(G) behaved like a uniform random integer near R(G) 2^m,
  it would equal 2^{m-1} with probability about 2^{-m} times the density of R at 1/2. With a window w this gives
  H_w(n) = Σ_G 2^{-m(G)} 1[|R(G) - 1/2| < w]/(2w), summed over 2-connected n-vertex graphs up to isomorphism. Over
  the exact census, H_{0.02}(n) = 0.078, 0.155, 0.49, 2.79 for n = 7, ..., 10, against true counts 1, 1, 2, 12, and
  19.1 for the 11-vertex graphs of minimum degree >= 3, against 43: the true counts are 2-13 times larger. Part of
  this is parity (Proposition 6 forces N even, a factor 2); beyond that the 2-adic valuation v of N is not geometric
  (over the non-bipartite connected 7-vertex graphs, v = 1, 2, 3 occur 278, 269, 119 times, against halving for a
  geometric law), and the small counts for n <= 10 are noisy. For larger n, H(n) is estimated by sampling G(n, m):
  (1/n!) Σ_m binom(binom(n,2), m) P_m(2-connected, |R - 1/2| < w) 2^{-m}/(2w), with w = 0.03, 2000 samples per m, and
  R by Monte Carlo with 4000 subgraphs for n >= 12 (so these are order-of-magnitude estimates; the 1/n! form weights
  each graph by 1/|Aut G|, which is 1 for almost all graphs). It gives log10 H(n) ≈ 2.4, 3.6, 5.0, 8.0, 11.5, 15.4,
  24.7, 36.0 for n = 12, 13, 14, 16, 18, 20, 24, 28: the increments grow, so H(n) grows faster than exponentially.

## 5. What remains open

The question itself. Corollary 3 and Theorem 2' show that in any infinite family the average degree satisfies
d̄ >= log2 n - 0.15, and Proposition 5 shows that self-similar edge-substitution families fail; on the other hand
the counts 1, 1, 2, 12, 61 for n = 7, ..., 11, the example on 12 vertices and the fast-growing heuristic H(n) of
Section 4 suggest that half graphs exist for every n >= 7.

*Authorship.* Text and code written by Claude Code agents directed by the author, who is responsible for the work.
Referees (AI models, each run in a fresh context; reports in `reviews/` of the repository
github.com/koolkao/half-connected-graphs): v0.1.0: Fable 5.2, CORRECT with minor fixes, and Gemini 4 Neon, FIXABLE;
fixes applied. v0.2.0 (Section 2b): Fable 5.2, ACCEPT WITH MINOR CORRECTIONS (`reviews/fable-2.md`); v0.2.0 delta
(summary, Section 2b, Section 4 additions, Section 5): Gemini 4 Neon, FIXABLE (`reviews/gemini-4-neon-2.md`; its
fixes applied, and its sharper Theorem 2'(c) adopted). Proposition 6 was suggested by Fable. The positive examples of
v0.2.0 are confirmed by independent counters; the completeness of the n = 11 census (geng, prefilter, `census.c`),
the gluing search and the heuristic were not independently re-implemented or refereed.
