# Referee report: Run 2 additions (draft for NOTE.md v0.2.0)

Checked by hand, no tools. NOTE.md was not available, so I re-derived the Lemma 4 identity directly for the case used; I could not check anything that depends on the statement of Theorem 2 or on the data for known half graphs.

## Proposition 6 (parity): CORRECT

- **N(G) = T_G(1, 2):** correct for connected G. Only F with r(F) = n − 1 survive at x = 1 (convention 0⁰ = 1), each with weight 1.
- **Reduction mod 2:** T has integer coefficients and (1, 2) ≡ (−1, 0) mod 2, so T(1, 2) ≡ T(−1, 0).
- **Chromatic identity:** P(G; k) = (−1)^{r(E)} k^{c(G)} T_G(1 − k, 0) becomes (−1)^{n−1} k T_G(1 − k, 0) for connected G. At k = 2 this gives T(−1, 0) = ±1 if G is bipartite and 0 otherwise.
- **Consequence:** a half graph is connected (N > 0), so n ≥ 3 gives m ≥ 2, N even, G not bipartite.
- **Spot checks:** trees have N = 1, C₄ has N = 5, K₃ has N = 4. K₂ (N = 1, bipartite) shows n ≥ 3 is needed.
- **Count:** 853 is the number of connected graphs on 7 vertices.

## Lemma 7 (threads): CORRECT

- **Case x = y:** x is a cut vertex because n − 3 ≥ 1, contradicting Theorem 1.
- **n ≥ 4 is necessary:** K₃ is a half graph (N = 4 = 2²) with adjacent degree-2 vertices.
- **Case x ≠ y, direct check of the identity:** condition on the three path edges.
  - All three kept (probability 1/8): G_{1/2} is connected iff the random subgraph of (G − u − v) with x and y identified is connected, which is R(L/e).
  - Exactly one missing (probability 3/8): u and v each hang off x or y, so G_{1/2} is connected iff (G − u − v)_{1/2} is, which is R(L − e).
  - Two or more missing (probability 1/2): u, v or {u, v} is cut off, contributing 0.
- **Multigraph L:** harmless. If xy ∈ E(G), L/e has a loop, which changes neither connectivity nor R.
- **Strictness:** R(L − e) < 1 because G − u − v has at least 2 vertices and the empty subgraph is disconnected; b > 0, so R(G) < 1/2.
- **Suggested fix (optional):** state the identity as R(G) = (1/8) R((G − u − v)/{x = y}) + (3/8) R(G − u − v). This avoids invoking Lemma 4 for a multigraph at all.

**Generalisation to k ≥ 2 internal vertices: CORRECT but redundant.**
- The type (2^{−(k+1)}, (k+1) 2^{−(k+1)}) is right, and c + b = (k+2)/2^{k+1} ≤ 1/2 with equality at k = 2.
- "The same argument" needs distinct endpoints and n ≥ 4; with equal endpoints you need the cut-vertex case, or G is a cycle.
- Any such path already contains two adjacent degree-2 vertices, so Lemma 7 excludes it. Either drop the paragraph or keep it only as a record of the type.

## Theorem 2', main bound R(G) ≤ exp(−μ + λ): CORRECT

- **Form of Janson:** Alon–Spencer has Ω finite, R random with independent coordinates, B_i = {A_i ⊆ R}, i ~ j iff i ≠ j and A_i ∩ A_j ≠ ∅, and Δ summed over ordered pairs. The bound P(∧ ¬B_i) ≤ e^{−μ+Δ/2} needs no hypothesis on ε.
- **Citation caveat:** from memory, in the 2nd edition this bound is the "and further" clause of Thm 8.1.1, whose first clause carries the P(B_i) ≤ ε hypothesis; in later editions it is Thm 8.1.1 itself. Cite the edition.
- **Setup:** A is the deleted set with p = 1/2 and B_v = {δ(v) ⊆ A}. Since G is simple, δ(u) ∩ δ(v) = {uv} or ∅, so P(B_u ∧ B_v) = 2^{−(d_u+d_v−1)}.
- **Δ/2 = λ:** the ordered sum counts each edge twice, so Δ/2 = Σ_{uv∈E} 2^{1−d_u−d_v}. The factor is right.
- **Degenerate cases:** an isolated vertex (δ(v) = ∅, P(B_v) = 1) and a K₂ component (δ(u) = δ(v)) are both fine; Janson needs neither non-empty nor distinct sets.
- **n ≥ 2 is needed:** for K₁, R = 1 > e^{−1}.
- **Spot checks:** K₂ gives e^{−1/2} ≥ 1/2; K₃ gives e^{−3/8} ≥ 1/2.

### (a): CORRECT

Taking logs of 1/2 ≤ e^{−μ+λ} gives μ − λ ≤ ln 2.

### (b): FIXABLE (one numerical constant)

- **Argument:** correct. AM–GM gives λ ≤ Σ_v d_v 4^{−d_v}, and d·2^{−d} is non-increasing for d ≥ 1 (1/2, 1/2, 3/8, 1/4, …), so λ ≤ δ 2^{−δ} μ.
- **δ = 3:** (8/5) ln 2 = 1.109035… < 1.1091. Correct.
- **δ = 4:** (4/3) ln 2 = 0.924196… < 0.9242. Correct.
- **δ = 5: wrong as written.** (32/27) ln 2 = 0.8215078… is greater than 0.8215. Replace with "< 0.8216".
- **Optional:** the argument works for any δ ≥ 1; δ = 2 gives μ ≤ 2 ln 2.

### (c): CORRECT

- An edge at a degree-2 vertex u contributes 2^{1−2−d_v} = 2^{−1−d_v} ≤ 1/16.
- By Lemma 7 these are 2n₂ distinct edges, for a total of at most n₂/8.
- The remaining edges contribute at most Σ_{d_v≥3} d_v 4^{−d_v} ≤ (3/8)(μ − n₂/4).
- Then (5/8) μ ≤ ln 2 + n₂/8 − 3n₂/32 = ln 2 + n₂/32, so μ ≤ (8/5) ln 2 + n₂/20.

**Corollary worth adding:** since μ ≥ n₂/4, (c) gives n₂/5 ≤ (8/5) ln 2, i.e. n₂ ≤ 8 ln 2 ≈ 5.55. So a half graph with n ≥ 4 has at most 5 vertices of degree 2.

## Remarks

**Remark (1): CORRECT, with a notation fix.**
- Jensen gives μ ≥ n 2^{−d̄}, so d̄ ≥ log₂ n − log₂ 1.1091, and log₂ 1.1091 ≈ 0.1494 < 0.15.
- n ≤ 1.1091·2^Δ follows from μ ≥ n 2^{−Δ}; this is a trivial bound, not Jensen.
- Δ here is the maximum degree but is Janson's Δ in the proof just above. Rename one of them.

**Remark (2): FIXABLE / partly unverifiable.**
- **"Asymptotically the heuristic R ≈ e^{−μ}":** imprecise. Theorem 2' is only an upper bound, and it matches e^{−μ} only when λ = o(1), for example when δ → ∞ with μ bounded (λ ≤ δ 2^{−δ} μ). Say that.
- **"Improves Theorem 2 when δ ≥ 3 or n₂ ≤ 2":** not checkable without Theorem 2. If Theorem 2 is μ ≤ 2 ln 2 ≈ 1.386, then (c) improves it for all n₂ ≤ 5, which by the corollary above is every half graph with n ≥ 4. Recheck the threshold.
- **"For all known half graphs (n ≤ 12) … μ ≤ 0.618": false as stated.** K₂ has μ = 1 and K₃ has μ = 3/4; both are half graphs. Add "with n ≥ 4".
- **"μ − λ ≤ 0.573":** K₂ gives 0.5 and K₃ gives 0.375, so no conflict there. I could not verify either number for the larger examples.

## Overall verdict

ACCEPT WITH MINOR CORRECTIONS. Proposition 6, Lemma 7, the Janson bound, (a) and (c) are correct. Three fixes are required:
1. In (b), change "(32/27) ln 2 < 0.8215" to "< 0.8216".
2. In Remark (2), restrict the μ ≤ 0.618 claim to n ≥ 4, and recheck the "n₂ ≤ 2" threshold against Theorem 2.
3. Resolve the Δ notation clash, and pin the Alon–Spencer edition for Thm 8.1.1.
