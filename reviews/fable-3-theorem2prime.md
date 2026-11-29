Warning: no stdin data received in 3s, proceeding without it. If piping from a slow command, redirect stdin explicitly: < /dev/null to skip, or wait longer.
# Referee report: Theorem 2′ and its corollaries

Checked by hand, no tools. Theorem 1, Theorem 2, Lemma 4 and Lemma 7 are taken as given.

## Main inequality, R(G) ≤ exp(−μ + λ): CORRECT

- **Setup.** With A the set of deleted edges (each with probability 1/2) and B_v = {E(v) ⊆ A}, this is exactly the Janson setting, and P(B_v) = 2^{−d_v}.
- **Dependencies.** In a simple graph, E(u) ∩ E(v) is {uv} if u and v are adjacent and empty otherwise. So u ~ v iff uv ∈ E, and P(B_u ∧ B_v) = 2^{−(d_u+d_v−1)}.
- **Normalisation.** The Alon–Spencer Δ runs over ordered pairs, so Λ/2 = Σ_{uv∈E} 2^{1−d_u−d_v} = λ. There is no factor-2 slip.
- **No ε hypothesis.** The form P(no B_v) ≤ exp(−μ + Δ/2) does hold with no bound on P(B_v). The Boppana–Spencer proof of this inequality uses only P(B_i | …) ≥ P(B_i) − Σ P(B_i ∧ B_j) and 1 − x ≤ e^{−x}.
- **Degenerate cases.** These are harmless: for K_2 the two sets E(u), E(v) coincide, which Janson allows; a vertex of degree 0 makes both sides consistent since R = 0; a disconnected G is trivial.
- **Last step.** Connected with n ≥ 2 implies no isolated vertex, so R(G) ≤ P(no B_v).

Minor gap (citation only): I could not confirm from memory that the ε-free form is numbered "Theorem 8.1.1" in the 3rd edition, since the numbering and statement differ between editions. Add a second, edition-independent citation such as Janson–Łuczak–Ruciński, *Random Graphs*, Theorem 2.18(i).

## Part (a), μ − λ ≤ ln 2: CORRECT

This is immediate from 1/2 = R(G) ≤ exp(−μ + λ).

## Part (b), μ ≤ ln 2 / (1 − δ2^{−δ}): CORRECT

- **AM–GM step.** 2·2^{−d_u}2^{−d_v} ≤ 4^{−d_u} + 4^{−d_v}, and each vertex v appears in d_v edges, so λ ≤ Σ_v d_v 4^{−d_v}.
- **Monotonicity.** d·2^{−d} takes the values 1/2, 1/2, 3/8, 1/4, 5/32, … and is non-increasing on integers d ≥ 1. Hence λ ≤ δ2^{−δ} μ.
- **Constants.**
  - δ = 3: (8/5) ln 2 = 1.109035… < 1.1091.
  - δ = 4: (4/3) ln 2 = 0.924196… < 0.9242.
  - δ = 5: (32/27) ln 2 = 0.821508… < 0.8216.
  - The limit as δ → ∞ is ln 2.

Remark, not an error: the argument only uses R ≥ 1/2, so (a) and (b) hold for every G with R(G) ≥ 1/2, not just half graphs. The restriction δ ≥ 3 is not needed for validity; δ = 1, 2 give μ ≤ 2 ln 2, which is merely weaker than Theorem 2.

## Part (c), λ ≤ (3/8)μ for n ≥ 4, hence μ ≤ (8/5) ln 2: CORRECT

I checked every step.

1. **Degrees.** n ≥ 4 and Theorem 1 give 2-connectivity, so all degrees are ≥ 2. V_3 is the set of vertices of degree ≥ 3 (the name is slightly misleading but defined).
2. **V_2 edges.** Lemma 7 makes V_2 independent, so there are exactly 2n_2 edges between V_2 and V_3. Each contributes exactly 2^{1−2−d_v} = 2^{−1−d_v}; no inequality is used here.
3. **V_3 edges.** Edges inside V_3 are bounded by AM–GM, giving Σ_{v∈V_3} d_3(v) 4^{−d_v}. Substituting d_3 = d_v − d_2 gives the displayed identity.
4. **First constant.** For d ≥ 3, d·4^{−d} ≤ (3/8)·2^{−d}.
5. **Second constant.** For d ≥ 3, 2^{−1−d} − 4^{−d} takes the values 3/64, 7/256, 15/1024, … and is decreasing, so its maximum is 3/64 at d = 3. The larger value 1/16 at d = 2 is irrelevant because v ∈ V_3.
6. **Assembly.** Σ_{v∈V_3} d_2(v) = 2n_2 and Σ_{v∈V_3} 2^{−d_v} = μ − n_2/4. So λ ≤ (3/8)(μ − n_2/4) + (3/64)(2n_2) = (3/8)μ − (3/32)n_2 + (3/32)n_2 = (3/8)μ. The cancellation is exact.
7. **Conclusion.** (5/8)μ ≤ μ − λ ≤ ln 2, so μ ≤ (8/5) ln 2 = 1.109035… < 1.1091.
8. **Small cases.** A half graph with n = 2 is K_2 (μ = 1). With n = 3 it is 2-connected, hence K_3 (μ = 3/4, and N = 4 = 2^{m−1}). So "every half graph has μ < 1.1091" holds.

No gaps. One clarification is worth making in the text: unlike (a) and (b), part (c) uses Theorem 1 and Lemma 7. It is therefore a statement about half graphs (R = 1/2 exactly), not about all graphs with R ≥ 1/2. The summary's "improving the 5/4 of Theorem 2" should be read with that in mind, because Theorem 2 covers R ≥ 1/2.

## Corollaries (Remark (1), Summary item 5, Section 5): CORRECT, one bound improvable

- **Average degree.** Jensen gives n·2^{−d̄} ≤ μ < 1.1091, and log2(1.1091) = 0.14939… < 0.15. So d̄ > log2 n − 0.15 holds, though the margin is thin and the constant should not be rounded further.
- **Maximum degree.** n ≤ 1.1091·2^Δ holds (in fact strictly).
- **k-degenerate.** d̄ < 2k gives n < 1.1091·4^k.
- **Planar.** d̄ < 6 gives n < 64·(8/5) ln 2 = 70.978…, so n ≤ 70.
- **Summary item 5 and Section 5.** Both are consistent with the above.
- **Remark (2).** λ ≤ δ2^{−δ}μ is correct. The figures μ − λ ≤ 0.573 and μ ≤ 0.618 are computational and not checkable here; 0.618 is consistent with the range 0.5625–0.6172 quoted in Section 2.

Optional sharpening, not an error: the planar bound discards the −6 in m ≤ 3n − 6. Using d̄ ≤ 6 − 12/n gives n·2^{12/n} ≤ 70.978. The left side is increasing for n ≥ 9, equals about 70.90 at n = 62 and about 71.89 at n = 63, so planar half graphs have n ≤ 62. The same refinement of Corollary 3(c) with the constant 5/4 gives n ≤ 71 instead of 79.

## Errors and gaps

1. **Citation (minor).** The edition and theorem number for the ε-free Janson form are unverified; add an edition-independent reference.
2. **Scope (presentational).** State explicitly that (c) is for half graphs only, while (a) and (b) hold whenever R(G) ≥ 1/2.
3. **Sharpening (optional).** Planar n ≤ 70 is correct but can be improved to n ≤ 62 at no cost.

No mathematical errors found.

OVERALL: CORRECT — Theorem 2′ (main inequality and parts (a), (b), (c)) and all corollaries drawn from it are valid as stated; only a citation check and two optional presentational improvements are suggested.
