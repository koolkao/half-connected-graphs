# Referee report: half graphs (R(G) = 1/2)

Every theorem, lemma, corollary and proposition is mathematically correct; the defects are small proof gaps, missing conventions and one false line in the computations section. I worked from the text only, so the computational claims for n ≥ 5 are unverified. The document gives necessary conditions only and does not answer the MathOverflow question (infinitely many n).

## Theorem 1 (blocks): CORRECT

- The product formula N(G) = ∏ N(B_i) is right for connected G, and each N(B_i) is a positive integer dividing 2^{m-1}, hence a power of 2.
- The count a_i ≤ m_i − 1 and the sum giving r ≤ 1 are right; r ≥ 1 because a connected graph with n ≥ 2 has an edge.
- Edge cases check out: m = 0 gives N = 0, K_2 gives N = 1 = 2^0, and the triangle gives N = 4 = 2^2.
- Cosmetic: say explicitly that N(B_i) ≥ 1 because blocks are connected.

## Theorem 2 (isolation inequality): CORRECT

- The disjointness of the cuts is right, but the parenthetical "or lie in neither cut" is garbled. Cleaner: an edge in δ(S_i) ∩ δ(S_j) has its S_i-end outside S_j, so its other end lies in S_j, and it joins S_i to S_j.
- Independence, P(A_i) = 2^{-|δ(S_i)|}, and "A_i implies disconnected" are all fine.
- If δ(S_i) is empty the factor is 0, which is consistent because G is then disconnected.
- The independent-set case needs singletons to be proper subsets, which holds since n ≥ 2.

## Corollary 2a: CORRECT

- I is independent, P(v ∈ I) = 1/(d(v)+1), and the averaging step and −ln(1−x) ≥ x are fine.
- All d(v) ≥ 1, so every factor is positive.
- The hypothesis "G connected" is redundant, since R ≥ 1/2 already forces it.

## Corollary 2b (average degree): CORRECT, but not sharp

- Convexity of f(t) = 2^{-t}/(t+1) and the Jensen step are right.
- The asymptotic d̄ ≥ log2 n − log2 log2 n − O(1) follows from 2^{d̄}(d̄+1) ≥ n/ln 2.
- The log log term is an artefact of the Caro–Wei step. A second-moment argument appears to remove it (my own derivation, please verify):
  - Let X be the number of isolated vertices of G_{1/2} and μ = E X = Σ_v 2^{-d(v)}.
  - For u ≠ v, P(A_u ∩ A_v) = 2^{-d_u-d_v} if non-adjacent and twice that if adjacent.
  - Using 2ab ≤ a² + b² on the adjacent pairs, E X² ≤ μ + μ² + Σ_u (d_u − 1) 4^{-d_u} ≤ (5/4)μ + μ².
  - Then 1/2 ≥ P(X > 0) ≥ μ²/E X² ≥ μ/(μ + 5/4), so μ ≤ 5/4 whenever R(G) ≥ 1/2.
  - Convexity of 2^{-t} gives n·2^{-d̄} ≤ 5/4, i.e. d̄ ≥ log2 n − log2(5/4).
- This matches the Remark's heuristic up to an additive constant, and would improve 2c to n ≤ (5/4)·2^Δ.

## Corollary 2c: CORRECT

- A k-degenerate graph has m < kn for k ≥ 1, so d̄ < 2k and the bound follows; k = 0 is vacuous.
- The maximum-degree bound uses d̄ ≤ Δ with a non-strict inequality, as stated.
- Planar: ln 2 · 64 · 7 ≈ 310.5, so n ≤ 310 is right.
- Minor-closed classes have bounded degeneracy (Mader; Kostochka; Thomason), so the finiteness claim holds.
- "Average degree → ∞" for an infinite family needs the one-line remark that there are finitely many graphs per n, so n → ∞.

## Remark (heuristic, not a theorem): loosely worded

- In G(n, q) with constant q < 1, degrees fluctuate by about √n, so Σ 2^{-d(v)} is not n·2^{-d}. The right quantity is n(1 − q/2)^{n-1}.
- The statement is fine only for graphs whose degrees are within O(1) of d, such as random regular graphs.
- "Right order" is only to leading term: Corollary 2b is log2 log2 n away from the heuristic.

## Lemma 3 (substitution): CORRECT WITH MINOR FIXES

- The three-case conditioning is right. In the third case a component of F_H avoiding {s, t} consists of interior vertices of H and is a component of the whole graph.
- Missing convention: R(K_1) = 1. It is needed when L = K_2, where L/e is a single vertex, but the notation section assumes n ≥ 2.
- L/e must keep parallel edges as independent edges; this is stated. Loops arise only if L itself is a multigraph and are harmless.
- L[e ← H] is simple when L and H are, even if st ∈ E(H), because e is deleted.
- Notation: d is used for degree, for the second type coordinate and inside d̄. Rename one of them.

## Consequences (i)–(iv): CORRECT WITH MINOR FIXES

- **(i)** τ = (f1 f2 − d1 d2, d1 d2) is right. It follows from the same conditioning argument, not literally from Lemma 3. If both networks contain the edge st the result is a multigraph; the formula holds for the multigraph but not after merging the two edges.
- **(ii)** With c_i = 1/2 the glued graph has c = 1/4 + (d1 + d2)/2, so the criterion d1 + d2 = 1/2 is right. Add that s_i ≠ t_i.
- **(iii)** R(G) = (3/4)c + (1/4)d, so 3c + d = 2 is right. Check: G − w = K_2 gives 3/2 + 1/2 = 2, the triangle.
- **(iv)** Deletion–contraction at p = 1/2 gives R(G1/e) = 1 − c1, and the stated identity follows. This step should be written out. Check: H = K_2 gives 0 = 0.

## Proposition 4: CORRECT WITH MINOR FIXES

- **Gap:** "Lemma 3 applied to the two coordinates" is not literally true, because Lemma 3 covers only c. The d-coordinate needs the same conditioning argument. It does work: in the third case an interior component of H contains neither terminal of K, so the d-state is impossible.
- The convention d(K/e') = 0 when e' = st is correct, since the terminals merge.
- The cases where e' shares one or no endpoint with {s, t} are fine, as is K/e' being a multigraph.
- Column bounds are right. M12 + M22 < 1 because the empty edge set of K − e' leaves at least 3 components. M11 < 1 because K/e' has at least 2 vertices. M21 ≤ 1 − M11 because the two events are disjoint.
- p(1) > 0 holds in both cases, the roots are real, and trace < 2 excludes both roots exceeding 1. Add one line that trace ≥ 0 makes the larger root the spectral radius.
- |V(K)| ≥ 3 is necessary: K = K_2 gives M11 = 1.
- For the "hence": R(L[e ← ·]) ≤ c_i + d_i → 0, which also covers L/e = K_1. "Geometrically" should read O(r^i) for any r > ρ(M), since M may be non-diagonalisable.
- The conclusion is true but weak: it covers one fixed (K, L, T) chain only.

## Computations (not theorems)

- The subset recursion is correct and O(3^n).
- By hand I confirm n = 2 (K_2), n = 3 (K_3) and n = 4 (none: C_4 gives 5 ≠ 8, K_4 − e gives 14 ≠ 16, K_4 gives 38 ≠ 32).
- **Error:** "Threshold graphs n ≤ 14: none" is false as written. K_2 and K_3 are threshold graphs and half graphs. It needs "for 4 ≤ n ≤ 14", plus a consistency check against the n = 7, 8, 9 hits.
- The text lists eight values for n = 2..9 and defers n = 10 to NOTES, so "agreeing with … 12" is unsupported here.
- geng -C does not produce K_2, so n = 2 must be handled separately.

## Already known in the literature? (references from memory, please check)

- **Theorem 1's ingredient:** block multiplicativity is standard. N(G) = T_G(1, 2) and the Tutte polynomial factorises over blocks. The power-of-2 counting corollary is trivial; I know of no source for it.
- **Theorem 2:** this is the classical edge-disjoint cut-packing upper bound for all-terminal reliability. See Colbourn, *The Combinatorics of Network Reliability* (1987), and work by Lomonosov–Polesskii and Brecht–Colbourn.
- **Corollary 2a:** the weighted Caro–Wei argument (Caro 1979, Wei 1981; Alon–Spencer) is standard. I do not know this application in print.
- **Lemma 3 and Consequences:** these are the standard 2-sum and edge-substitution formulas. See Brylawski (1971) on series-parallel networks, Negami (1987) and Andrzejak (1998) on splitting formulas, and Brown–Colbourn, "Roots of the reliability polynomial" (1992).
- **Proposition 4:** a routine transfer-matrix observation; not known to me as stated.
- **Recursion in half.c:** standard; compare Buzacott (1980).
- **The R(G; 1/2) = 1/2 problem itself:** I know of no prior literature.

OVERALL: CORRECT
