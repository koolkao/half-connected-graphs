# Referee Report — v0.2.0 Delta

---

## 1. Summary Items 4–5

**Verdict: FIXABLE**

### Item 4
* **Dependence on unverified prefilter rigor.** The claim "there are exactly **61** half graphs on 11 vertices" rests on the `census.c` prefilter in Section 4, whose arithmetic rigor (exact vs. floating-point rounding) is not established in the text (see Section 4a below).
  * *Fix:* Establish the exactness or rounding guard of the prefilter in Section 4; otherwise qualify "exact" until confirmed.
* **Implicit minimum-degree partition.** Splitting 11-vertex half graphs into "18 with a vertex of degree 2, 43 with minimum degree >= 3" uses $\delta(G) \ge 2$ from Theorem 1 without mentioning it.
  * *Fix:* Write "(by Theorem 1, $\delta \ge 2$: 18 with $\delta = 2$, 43 with $\delta \ge 3$)".
* **Inconsistent version tagging.** Item 5 is tagged `(v0.2.0)` whereas the v0.2.0 additions in item 4 (completing $n=11$, the $n=12$ example) are untagged.
  * *Fix:* Tag v0.2.0 changes consistently or remove inline `(v0.2.0)` tags in the Summary and record version changes in a separate changelog.

### Item 5
* **Missing hypothesis (false as stated): "$N(G)$ is odd iff $G$ is bipartite."** Counterexample: any disconnected bipartite graph (e.g. $\overline{K_2}$ or $2K_2$) is bipartite yet has $N(G) = 0$, which is even. Proposition 6 correctly includes "For a connected graph $G$".
  * *Fix:* Change to "For connected $G$, $N(G)$ is odd iff $G$ is bipartite".
* **Missing hypothesis (false as stated): "$R(G) \le \exp(-\mu + \lambda)$."** Counterexample: $G = K_1$ ($n = 1$) has $R(K_1) = 1$, $\mu = 2^0 = 1$, $\lambda = 0$, violating $1 \le e^{-1}$. Theorem 2' correctly requires $n \ge 2$.
  * *Fix:* Add "for $n \ge 2$".
* **Missing hypothesis for the $\mu$ bound.** The clause "so $\mu \le \ln 2 / (1 - \delta 2^{-\delta})$ for minimum degree $\delta \ge 3$" follows the general bound $R(G) \le \exp(-\mu + \lambda)$ without specifying that $G$ is a half graph (or satisfies $R(G) \ge 1/2$).
  * *Fix:* Write "so every half graph with minimum degree $\delta \ge 3$ satisfies $\mu \le \ln 2 / (1 - \delta 2^{-\delta})$".
* **Rounded-down upper bound and missing limit variable: "(1.109 at $\delta = 3$, tending to $\ln 2$)."** By hand, $(8/5)\ln 2 = 1.6 \times 0.69314718\dots = 1.10903549\dots > 1.109$. Presenting $1.109$ as the value of an upper bound understates it; also "tending to $\ln 2$" omits "as $\delta \to \infty$".
  * *Fix:* Write "($< 1.1091$ at $\delta = 3$, tending to $\ln 2$ as $\delta \to \infty$)".
* **Notation inconsistency.** Item 5 uses Unicode `μ`, `λ`, `δ`, `Σ` and `deg u`, while Section 2b uses ASCII `mu`, `lambda`, `delta`, `sum` and `d_u`.
  * *Fix:* Standardise on one notation throughout the note.

---

## 2. Section 2b

### 2.1 Proposition 6 (parity)

**Verdict: CORRECT**

* **Hand verification.**
  * For connected $G$ with $n \ge 1$, $r(E) = n - 1$, and $T_G(x, y) = \sum_{F \subseteq E} (x-1)^{r(E)-r(F)}(y-1)^{|F|-r(F)}$. At $x = 1, y = 2$, only terms with $r(F) = n - 1$ (connected spanning subgraphs) survive, each with weight $1$, giving $T_G(1, 2) = N(G)$ (including $n = 1$: $T_{K_1}(x, y) = 1 = N(K_1)$).
  * Since $T_G \in \mathbb{Z}[x, y]$, $T_G(1, 2) \equiv T_G(-1, 0) \pmod 2$.
  * From Whitney's expansion $P(G; k) = \sum_{F \subseteq E} (-1)^{|F|} k^{c(F)}$, substituting $c(F) = n - r(F)$ and $c(G) = 1$ gives $(-1)^{n-1} k T_G(1-k, 0) = \sum_{F \subseteq E} (-1)^{2(n-1) - 2r(F) + |F|} k^{1 + n - 1 - r(F)} = P(G; k)$. At $k = 2$, $P(G; 2) = (-1)^{n-1} 2 T_G(-1, 0) \in \{2, 0\}$ according as $G$ is bipartite or not, so $T_G(-1, 0) = (-1)^{n-1}$ (odd) iff $G$ is bipartite, and $0$ (even) otherwise.
  * For a half graph with $n \ge 3$, $N(G) = 2^{m-1} > 0$ implies $G$ is connected, so $m \ge n - 1 \ge 2$, hence $2^{m-1}$ is even and $G$ is not bipartite. (The check on all $853$ connected 7-vertex graphs matches OEIS A001349.)
* **Undefined notation.** The rank function $r(F)$ is used in the definition of $T_G(x, y)$ without being defined.
  * *Fix:* Define "$r(F) = n - c(F)$, where $c(F)$ is the number of connected components of $(V, F)$".

### 2.2 Lemma 7 (threads) and the thread remark

**Verdict: FIXABLE**

* **Hand verification of Lemma 7.**
  * If $u, v$ are adjacent degree-2 vertices with other neighbours $x, y$ respectively, simplicity gives $x \notin \{u, v\}$ and $y \notin \{u, v\}$. If $x = y$, then $x$ separates $\{u, v\}$ from $V \setminus \{x, u, v\}$ (size $n - 3 \ge 1$), contradicting 2-connectivity (Theorem 1).
  * For $x \neq y$, conditioning on the 3 edges $xu, uv, vy$: all 3 kept (prob $1/8$) merges $x$ and $y$; exactly 1 missing (3 outcomes, prob $3/8$) attaches $u, v$ as trees to $x$ or $y$ without linking $x$ to $y$; $\ge 2$ missing (4 outcomes, prob $4/8$) isolates $u$, $v$, or $\{u, v\}$ (which is proper since $n - 2 \ge 2$). Thus $R(G) = (1/8) R((G - u - v)/\{x = y\}) + (3/8) R(G - u - v)$.
  * Since $R((G - u - v)/\{x = y\}) \le 1$ (including $n = 4$, where the identified graph has 1 vertex and $R = 1$) and $G - u - v$ has $n - 2 \ge 2$ vertices so $R(G - u - v) \le 1 - 2^{-m(G-u-v)} < 1$, we get $R(G) < 1/8 + 3/8 = 1/2$.
* **Edge-case gap: self-loops on vertex identification.** If $xy \in E(G)$, then identifying $x = y$ in $G - u - v$ turns $xy$ into a self-loop. The Notation section specifies that multigraphs keep parallel edges as independent edges, but says nothing about loops or vertex identification of non-edges/edges.
  * *Fix:* Add to Notation that vertex identification may create self-loops, which have no effect on $R$ (or state in Lemma 7 that $(G - u - v)/\{x = y\}$ drops any resulting loop $xy$, since keeping or deleting a loop does not change connectivity).
* **Forward references and undefined terminology.**
  * The proof of Lemma 7 cites `(as in Lemma 4)`, which appears later in Section 3.
  * The thread remark uses `type`, `c`, and `b` before they are defined in Section 3.
  * *Fix:* Either move Lemma 7 and the thread remark into Section 3 after Lemma 4, or remove the forward reference in Lemma 7 and explicitly cite "(in the notation of Section 3)" in the remark.
* **Hand verification and wording of the thread remark.**
  * A path $P_{k+2}$ with $k \ge 2$ internal vertices has $k + 1$ edges: $c = 2^{-(k+1)}$ (all edges kept), $b = (k+1)2^{-(k+1)}$ (exactly 1 edge missing), and $c + b = (k+2)/2^{k+1} \le 1/2$ for $k \ge 2$ (equality at $k = 2$: $4/8 = 1/2$).
  * *Wording/precision:* "a path whose $k \ge 2$ internal vertices all have degree 2" is tautological for a path as a standalone network; it means a path network on $k + 2$ vertices (corresponding to a thread in $G$ whose $k$ internal vertices have degree 2 in $G$). Also, at $k = 2$, $c + b = 1/2$ alone only implies $R(G) \le 1/2$, not $R(G) < 1/2$, without also noting $R(G - \text{internal}) < 1$.
  * *Fix:* Rephrase to "a path network with $k \ge 2$ internal vertices (representing a path in $G$ whose internal vertices have degree 2) has type $\dots$".
* **Undefined notation.** Uses $d_u, d_v$ whereas Notation defines `deg v`.
  * *Fix:* Define $d_v := \deg v$ in Notation or use `deg u`, `deg v`.

### 2.3 Theorem 2' (Janson bound) and Remarks

**Verdict: FIXABLE**

* **Hand verification of Janson's inequality, hypotheses, and factor in $\lambda$.**
  * Setup: $\Omega = E$, $A \subseteq E$ includes each edge independently with probability $1/2$, $B_v = \{E(v) \subseteq A\}$ where $E(v)$ is the set of edges incident to $v$. Each $B_v$ is an increasing event of the required form, with $P(B_v) = 2^{-d_v}$.
  * Simplicity of $G$: for $u \neq v$, $E(u) \cap E(v) \neq \emptyset \iff uv \in E$, in which case $|E(u) \cap E(v)| = 1$ and $|E(u) \cup E(v)| = d_u + d_v - 1$, so $P(B_u \wedge B_v) = 2^{-(d_u + d_v - 1)} = 2^{1 - d_u - d_v}$.
  * Hypotheses and factor of $1/2$: By the Boppana–Spencer / Alon–Spencer (3rd ed., Theorem 8.1.1) proof, ordering vertices $1, \dots, n$ and applying FKG to decreasing events conditioned on $B_i$ yields $P(B_i \mid \bigwedge_{j<i} \overline{B_j}) \ge P(B_i) - \sum_{j<i,\, j \sim i} P(B_i \wedge B_j)$, hence $P(\bigwedge_i \overline{B_i}) \le \exp(-\mu + \sum_{j<i,\, j \sim i} P(B_i \wedge B_j)) = \exp(-\mu + \Lambda/2)$, where $\Lambda = \sum_{(u,v): u \neq v, uv \in E} P(B_u \wedge B_v)$ runs over **ordered** pairs. No upper bound on $P(B_v)$ is required; even isolated vertices ($d_v = 0$, $E(v) = \emptyset$, $P(B_v) = 1$) satisfy the inequality trivially since LHS $= 0$.
  * Dividing by 2 converts ordered adjacent pairs to unordered edges: $\Lambda / 2 = \sum_{uv \in E} 2^{1 - d_u - d_v} = \lambda$. (Sharpness check on $K_2$ with deletion probability $p$: $1 - p \le e^{-2p + p} = e^{-p}$, matching to first order; any other factor in $\lambda$ fails.)
  * For $n \ge 2$, connectivity implies no isolated vertex, so $R(G) \le P(\text{no } B_v \text{ occurs}) \le \exp(-\mu + \lambda)$. For a half graph, $1/2 \le \exp(-\mu + \lambda) \iff \mu - \lambda \le \ln 2$, proving **(a)**.
* **Hand verification of (b) and constants.**
  * AM–GM: $2^{1 - d_u - d_v} = 2 \cdot 2^{-d_u} 2^{-d_v} \le 4^{-d_u} + 4^{-d_v}$. Summing over $uv \in E$ counts each $v$ exactly $d_v$ times: $\lambda \le \sum_v d_v 4^{-d_v} = \sum_v (d_v 2^{-d_v}) 2^{-d_v}$.
  * For **integers** $d \ge 1$, $(d+1)2^{-(d+1)} / (d 2^{-d}) = (d+1)/(2d) \le 1$, so $d_v 2^{-d_v} \le \delta 2^{-\delta}$. Thus $\lambda \le \delta 2^{-\delta} \mu$, and for $\delta \ge 3$ we have $1 - \delta 2^{-\delta} \ge 5/8 > 0$, giving $\mu \le \ln 2 / (1 - \delta 2^{-\delta})$.
  * Constants (using $\ln 2 = 0.69314718056\dots$):
    * $\delta = 3$: $1 - 3/8 = 5/8 \implies (8/5)\ln 2 = 1.6 \times 0.69314718\dots = 1.10903549\dots < 1.1091$. Correct.
    * $\delta = 4$: $1 - 4/16 = 3/4 \implies (4/3)\ln 2 = 0.92419624\dots < 0.9242$. Correct.
    * $\delta = 5$: $1 - 5/32 = 27/32 \implies (32/27)\ln 2 = 0.82150777\dots < 0.8216$. Correct.
    * As $\delta \to \infty$, $\delta 2^{-\delta} \to 0$, so the bound tends to $\ln 2$. Correct.
* **Hand verification of (c) and constants.**
  * For $n \ge 4$, Theorem 1 gives $\delta \ge 2$ and Lemma 7 gives that $V_2 = \{u : d_u = 2\}$ is an independent set.
  * Each of the $2 n_2$ edges $uv$ with $u \in V_2$ has $d_v \ge 3$ and contributes $2^{1 - 2 - d_v} = 2^{-1 - d_v} \le 2^{-4} = 1/16$ to $\lambda$; these $2 n_2$ edges are distinct, contributing at most $2 n_2 / 16 = n_2 / 8$.
  * Remaining edges lie inside $V_{\ge 3} = \{v : d_v \ge 3\}$; by AM–GM they contribute at most $\sum_{v \in V_{\ge 3}} d_{V_{\ge 3}}(v) 4^{-d_v} \le \sum_{v \in V_{\ge 3}} d_v 4^{-d_v} \le (3/8) \sum_{v \in V_{\ge 3}} 2^{-d_v} = (3/8)(\mu - n_2/4)$.
  * Combining with (a): $\mu \le \ln 2 + n_2/8 + (3/8)\mu - (3/32) n_2 \implies (5/8)\mu \le \ln 2 + n_2/32 \implies \mu \le (8/5)\ln 2 + (8/5)(n_2/32) = (8/5)\ln 2 + n_2/20$. Every constant ($1/16$, $n_2/8$, $3/8$, $n_2/4$, $n_2/32$, $5/8$, $n_2/20$) is exact.
  * *(Note for sharpening, not an error)*: Keeping $d_{V_{\ge 3}}(v) = d_v - d_{V_2}(v)$ in the second sum subtracts $\sum_{uv \in E(V_2, V_{\ge 3})} 4^{-d_v}$, replacing $2^{-1-d_v} \le 1/16$ by $2^{-1-d_v} - 4^{-d_v} \le 3/64$ (attained at $d_v = 3$). Then the $E(V_2, V_{\ge 3})$ contribution is at most $2 n_2 \cdot (3/64) = (3/32) n_2$, which cancels $-(3/32) n_2$ identically, yielding $\lambda \le (3/8)\mu$ and hence $\mu \le (8/5)\ln 2 < 1.1091$ for **all** half graphs with $n \ge 4$ (and indeed for $n = 2, 3$ directly since $1, 3/4 < 1.1091$), eliminating the $n_2/20$ term and the $\delta \ge 3$ restriction in (b) for $\delta = 3$.
* **Hand verification of Remarks (1)–(2).**
  * Remark (1): $2^{0.15} = \exp(0.15 \ln 2) = \exp(0.103972\dots) = 1.109569\dots > 1.1091$, so $\log_2(1.1091) < 0.15$ and $\bar{d} \ge \log_2 n - \log_2(1.1091) > \log_2 n - 0.15$. Exact. Also $\mu \ge n 2^{-D} \implies n \le 1.1091 \cdot 2^D$. Exact.
  * Remark (2): For $n \ge 4$, $(8/5)\ln 2 + n_2/20$ equals $1.1090, 1.1590, 1.2090, 1.2590$ for $n_2 = 0, 1, 2, 3$, so it is $< 5/4 = 1.25$ iff $n_2 \le 2$. Exact for $n \ge 4$.
* **Concrete errors, gaps, and notation issues in Theorem 2' and Remarks:**
  1. **False monotonicity claim for real $d \ge 1$.** The proof of (b) writes "The function $d \mapsto d 2^{-d}$ is non-increasing for $d \ge 1$." As a real function, $f'(x) = 2^{-x}(1 - x \ln 2) > 0$ on $[1, 1/\ln 2) \approx [1, 1.4427)$, with $f(1/\ln 2) \approx 0.5307 > 0.5 = f(1) = f(2)$. It is non-increasing only on **integers** $d \ge 1$ (or on real $d \ge 2$).
     * *Fix:* Write "for integers $d \ge 1$" (matching Theorem 2's phrasing) or "for $d \ge 2$".
  2. **Missing $n \ge 4$ hypothesis in Remark (2).** Remark (2) claims Theorem 2' "improves Theorem 2 ($\mu \le 5/4$) when $\delta \ge 3$ or $n_2 \le 2$." For $n = 2$ ($K_2$), $n_2 = 0 \le 2$, yet part (c) requires $n \ge 4$ and Theorem 2'(a) with $\lambda \le (1/2)\mu$ only yields $\mu \le 2 \ln 2 \approx 1.386 > 5/4$.
     * *Fix:* Write "when $\delta \ge 3$, or when $n \ge 4$ and $n_2 \le 2$".
  3. **Symbol collision and undefined symbol: $\delta$ vs. $\delta(v)$.** Theorem 2' uses `delta` for minimum degree in (b) and `δ(v)` (undefined) for the set of edges incident to $v$ in the proof.
     * *Fix:* Define and use $E(v)$ for the set of edges incident to $v$, reserving $\delta$ for minimum degree.
  4. **Notation inconsistency: $D$ vs. $\Delta$.** Remark (1) denotes maximum degree by $D$, whereas Summary item 2 and Corollary 3 denote it by $\Delta$.
     * *Fix:* Use $\Delta$ in Remark (1).
  5. **Cross-section staleness.** Remark (2) cites "all known half graphs with $n \ge 4$ ($n \le 12$), $\mu - \lambda \le 0.573$ and $\mu \le 0.618$", whereas Section 2, Remark (1) still states "For the known half graphs with $n = 7, \dots, 11$, $\mu$ ranges over $0.5625\text{--}0.6172$" (v0.1.0 data, omitting $n=12$ and possibly stale for the 43 new $n=11$ graphs).
     * *Fix:* Update Section 2, Remark (1) to match the v0.2.0 dataset ($n = 7, \dots, 11$ complete plus the $n=12$ example) and state consistent precision.

---

## 3. Section 4 — New Computational Paragraphs

### 3.1 $n = 11$ minimum degree $\ge 3$ census and prefilter

**Verdict: FIXABLE**

* **Hand verification of the prefilter mathematics.**
  * Let $D$ be the event that $G_{1/2}$ is disconnected. Since $R(G) = 1/2 \iff P(D) = 1/2$, skipping $G$ whenever $1/2 \notin [L, U]$ is sound provided $L \le P(D) \le U$.
  * *Upper bound $U$:* Every disconnected $n$-vertex graph has at least one component of size $\le \lfloor n/2 \rfloor$, so $D = \{Y \ge 1\}$ where $Y$ is the number of components of size $\le n/2$. By Markov's inequality, $P(D) = P(Y \ge 1) \le \mathbb{E}[Y] = U$. Rigorous.
  * *Lower bound $L$:* Let $\mathcal{F} = \{\{v\} : v \in V\} \cup \{\{u, v\} : uv \in E\}$ and $C_S$ be the event that $S$ is a connected component of $G_{1/2}$. For $n \ge 3$, every $S \in \mathcal{F}$ has $|S| < n$, so $\bigcup_{S \in \mathcal{F}} C_S \subseteq D$. By the second-order Bonferroni inequality, $P(D) \ge P(\bigcup_{S \in \mathcal{F}} C_S) \ge \sum_{S \in \mathcal{F}} P(C_S) - \sum_{\{S, T\} \subset \mathcal{F}} P(C_S \wedge C_T) =: L$ (noting $C_S \wedge C_T = \emptyset$ whenever $S \cap T \neq \emptyset$). Rigorous for $n \ge 3$.
  * *64-bit overflow check for $n = 11$:* $m \le \binom{11}{2} = 55$, so $2^{e(S)} \le 2^{55} < 2^{63}$, and every term and partial sum in the subset recursion is bounded by $2^{e(S)} \le 2^{55}$. Signed or unsigned 64-bit integer arithmetic cannot overflow for $n \le 11$.
* **Concrete gaps and inconsistencies:**
  1. **Floating-point rounding risk in the "rigorous prefilter."** The text calls the prefilter "rigorous" without stating whether $L$ and $U$ are computed in exact integer/dyadic arithmetic or in IEEE-754 floating point with an explicit rounding guard $\varepsilon$ (testing $U < 1/2 - \varepsilon$ or $L > 1/2 + \varepsilon$). Unprotected floating-point evaluation of $L, U$ near $1/2$ is not rigorous and can falsely discard half graphs.
     * *Fix:* State explicitly whether `census.c` computes $L$ and $U$ in exact integer arithmetic or in floating point with a proven guard margin (and give the bound).
  2. **Underspecified prefilter bounds.** The text says "the Bonferroni lower bound over components of size $\le 2$" without specifying (i) that it is the **second-order** Bonferroni bound, (ii) that $n \ge 3$ is required so a size-2 component forces disconnectedness, (iii) that $1/2 \in [L, U]$ tests $P(\text{disconnected}) = 1 - R(G) = 1/2$, and (iv) whether $U$ computes $\mathbb{E}[Y]$ exactly (summing $R(G[S]) 2^{-e(S, V\setminus S)}$) or uses a looser upper bound (e.g. summing $2^{-e(S, V\setminus S)}$).
     * *Fix:* State these four details concisely in one sentence.
  3. **Contradiction with Section 4 opening sentence.** Section 4 opens with `All counts are exact (128-bit integers); code in code/.` The v0.2.0 paragraph then states `census.c` uses **64-bit arithmetic** and `frontier.py` uses **Python integers**. It also omits why 64-bit suffices for $n = 11$ ($m \le 55 \implies 2^m \le 2^{55} < 2^{63}$).
     * *Fix:* Revise the opening line to `All counts are exact (128-bit integers in half.c, 64-bit integers in census.c — safe since m <= 55 for n <= 11 — and arbitrary-precision integers in frontier.py)`.
  4. **Verification scope.** `frontier.py` and `brute.c` verify only the 43 positive hits (no false positives), not the 577,050,190 skipped/rejected graphs (no false negatives); unprefiltered cross-checks cover only $n \le 10$. (The count $577{,}050{,}233$ and the $43$ hits cannot be verified from the text alone.)
     * *Fix:* Explicitly distinguish positive-hit verification from completeness verification (which rests on `geng`, `census.c`, and the prefilter).
  5. **Unexplained jargon.** `(geng -C -d3 11, 60 classes)` does not explain what "60 classes" means (nauty's `res/mod` parallel splitting).
     * *Fix:* Write `(geng -C -d3 11, split across 60 mod-classes)` or drop `60 classes`.

### 3.2 The $n = 12$ example

**Verdict: FIXABLE**

* **Hand verification of graph6 string `KuX}BEVKci`_`.**
  * Header `'K'` = ASCII $75 \implies n = 75 - 63 = 12$. Remaining 11 characters give $11 \times 6 = 66 = \binom{12}{2}$ bits:
    `u`(54=`110110`), `X`(25=`011001`), `}`(62=`111110`), `B`(3=`000011`), `E`(6=`000110`), `V`(23=`010111`), `K`(12=`001100`), `c`(36=`100100`), `i`(42=`101010`), `` ` ``(33=`100001`), `_`(32=`100000`).
  * Edge count: $4+3+5+2+2+4+2+2+3+2+1 = 30 = m$, consistent with `m = 30` and $N = 2^{29}$ if half graph.
  * Degree sequence: $(7, 6, 6, 6, 5, 5, 5, 5, 5, 4, 4, 2)$ (sum $60 = 2m$). Vertex $11$ has degree $2$ with neighbours $4, 5$ (which are adjacent, so $G$ contains triangle $\{4, 5, 11\}$ and is non-bipartite; $n_2 = 1$). Removing vertex $11$ leaves a connected 11-vertex graph; $\mu = 1/4 + 2/16 + 5/32 + 3/64 + 1/128 = 75/128 = 0.5859375 \le 0.618$. (Exact verification of $N(G) = 2^{29}$ cannot be done by hand.)
* **Concrete errors and issues:**
  1. **Markdown backtick corruption bug.** In the raw Markdown, `KuX}BEVKci`_` contains a literal backtick `` ` `` and is not fenced in double backticks. Its internal backtick pairs with the opening backtick of `` `data/half_n12_example.g6` ``, corrupting the rendered graph6 string and inverting every inline code span (`data/half_n12_example.g6`, `census.c`, `frontier.py`, `brute.c`) through the end of the paragraph.
     * *Fix:* Fence the graph6 string with double backticks: `` ``KuX}BEVKci`_`` ``.
  2. **Terminology mismatch.** "`t2rand.c` samples random connected 11-vertex networks and tests $3c + b = 2$ at every pair": in Section 3, a *network* $(H; s, t)$ already carries two specified terminals.
     * *Fix:* Write "samples random connected 11-vertex graphs and tests $3c + b = 2$ at every vertex pair $(s, t)$".
  3. **64-bit scope for `census.c` at $n = 12$.** For general $n = 12$, $\binom{12}{2} = 66 > 64$, so 64-bit `census.c` is safe on this example only because $m = 30 < 63$.
     * *Fix:* Note "(safe in 64-bit since $m = 30$)".

### 3.3 Gluing search

**Verdict: FIXABLE**

* **Hand verification of the gluing condition.**
  * By Consequence (i), gluing network $(H; s, t)$ of type $(c, b)$ to a half graph $(G_2; s_2, t_2)$ of type $(1/2, b_2)$ (at most one of $st, s_2 t_2$ an edge) yields $R(G) = (c + b)(1/2 + b_2) - b b_2 = c(1/2 + b_2) + b/2$. Setting $R(G) = 1/2$ gives $c(1 + 2 b_2) = 1 - b$.
* **Concrete errors and gaps:**
  1. **Division-by-zero error and missed solution at $c = 0$.** Writing "gives a half graph iff $(1 - b)/c = 1 + 2 b_2$" divides by $c$ without assuming $c > 0$. If $H$ is disconnected ($c = 0$), $(1 - b)/c$ is undefined; moreover, $H = \overline{K_2}$ ($c = 0, b = 1$) **does** satisfy $c(1 + 2 b_2) = 1 - b$ and trivially produces the half graph $G_2$ itself. (For $|V(H)| \ge 3$, $c + b < 1$ so $c = 0$ cannot solve $c(1 + 2 b_2) = 1 - b$.)
     * *Fix:* Write "$c(1 + 2 b_2) = 1 - b$, i.e. $(1 - b)/c = 1 + 2 b_2$ for connected $H$ ($c > 0$)" (and specify $|V(H)| \ge 3$ if excluding the trivial $H = \overline{K_2}$).
  2. **False claim for $G_2 = K_2$ ("only produced the triangle").** The search matches against "all pairs of the half graphs with $n \le 11$ (v0.1 list) and $n = 12$". The $n \le 11$ list includes $G_2 = K_2$ ($b_2 = 1/2$, $1 + 2 b_2 = 2$). For $G_2 = K_2$, the condition $(1 - b)/c = 2 \iff 2c + b = 1$ holds for $H = G - e$ for **every** half graph $G$ on $\le 10$ vertices and every edge $e \in E(G)$ (gluing $H$ to $K_2$ simply restores $e$). Thus the statement that matching only produced the triangle is false unless $G_2 = K_2$ (i.e. $n(G_2) \ge 3$) was excluded.
     * *Fix:* Explicitly state that $G_2$ ranges over half graphs with $3 \le n(G_2) \le 11$ (v0.1 list) and the $n = 12$ example (and clarify whether $|V(H)| \ge 3$ and $H$ connected).
  3. **Imprecise description of the $G_2 = K_3$ match.** Saying the match "only produced the triangle, i.e. Consequence (iii) again" has two wording flaws: (a) it matched $G_2 = K_3$ (gluing $H$ to a triangle), rather than producing the triangle $K_3$ itself; (b) gluing $H$ (with $st \notin E(H)$) to $K_3$ ($b_2 = 1/4$) gives $3c + 2b = 2$, which corresponds to the *adjacent-neighbours* special case of Consequence (iii) ($3c' + b' = 2$ for $H + st$, where $c' = c + b/2, b' = b/2$), not all of Consequence (iii).
     * *Fix:* Write "only matched $G_2 = K_3$, i.e. the adjacent-neighbours case of Consequence (iii)".
  4. **Overbroad phrasing and cross-bullet inconsistency.** "and $n = 12$" should read "and the $n = 12$ example". In addition, the immediately following bullet (`Constructions tried without new hits`) still cites "all 848 edge-contexts of the known half graphs ($n \le 11$)" without the `(v0.1 list)` qualifier, contradicting the v0.2.0 count of 61 graphs on $n = 11$.
     * *Fix:* Change "and $n = 12$" to "and the $n = 12$ example", and add `(v0.1 list)` to the `848 edge-contexts` bullet.

### 3.4 Heuristic $H(n)$

**Verdict: FIXABLE**

* **Hand verification of reported numbers.**
  * Exact-census ratios (true / $H(n)$): $1/0.078 = 12.82$, $1/0.155 = 6.45$, $2/0.49 = 4.08$, $12/2.79 = 4.30$, and $43/19.1 = 2.25$ ($n = 11, \delta \ge 3$). The range "2–13 times larger" is arithmetically accurate.
  * Sanity check of $\log_{10} H(n)$ against $\log_{10}\!\left(\frac{1}{n!}\sum_m \binom{\binom{n}{2}}{m} 2^{-m}\right) = \log_{10}\!\left(\frac{1}{n!}(3/2)^{\binom{n}{2}}\right)$: for $n = 12, 13, 14, 16, 18, 20$ the latter equals $2.94, 3.94, 5.08, 7.81, 11.14, 15.07$, against reported $\log_{10} H(n) \approx 2.4, 3.6, 5.0, 8.0, 11.5, 15.4$. Since $m_{1/2} \approx n \ln(n/\ln 2)$ crosses the binomial peak $\binom{n}{2}/3$ near $n = 20$ ($67$ vs. $63$) and the density $\rho_m(1/2) = P_m(|R - 1/2| < w)/(2w)$ can exceed $1$ (here $\sim 2\text{--}5$), the magnitudes are mutually consistent, and asymptotically $\ln H(n) \sim n (\ln n)^2$ is indeed super-exponential.
* **Concrete errors, gaps, and overclaims:**
  1. **Undefined symbol $\rho_G$ and unspecified sum.** `H(n) = Σ_G 2^{-m} ρ_G` never defines $\rho_G$ and never specifies the domain of $\sum_G$. For a single deterministic graph $G$, $R(G)$ is a fixed number, so a per-graph density $\rho_G$ is meaningless unless defined explicitly as the window-smoothed weight $\rho_G := \frac{1}{2w} \mathbf{1}[|R(G) - 1/2| < w]$ (making $H$ depend on $w$), or reformulated per edge count $m$ using the empirical density $\rho_m(1/2)$ of $R(G)$ over 2-connected $(n, m)$-graphs.
     * *Fix:* Define $H_w(n)$ explicitly, e.g. $H_w(n) := \sum_G \frac{2^{-m(G)}}{2w} \mathbf{1}[|R(G) - 1/2| < w]$ over unlabelled 2-connected $n$-vertex graphs $G$, and state the corresponding density interpretation.
  2. **Unacknowledged unlabelled vs. labelled ($1/|\mathrm{Aut}(G)|$) mismatch.** Summing over the exact unlabelled census weights each isomorphism class $G$ by $1$, whereas the sampled estimator $\frac{1}{n!}\sum_m \binom{\binom{n}{2}}{m} P_m(\text{2-connected}, |R - 1/2| < w) \frac{2^{-m}}{2w}$ equals $\sum_{\text{unlabelled } G} \frac{1}{|\mathrm{Aut}(G)|} \frac{2^{-m(G)}}{2w} \mathbf{1}[|R(G) - 1/2| < w]$, weighting each class by $1/|\mathrm{Aut}(G)| \le 1$. These agree only asymptotically as $n \to \infty$, not identically at small $n$.
     * *Fix:* State that the $1/n!$ estimator weights each isomorphism class by $1/|\mathrm{Aut}(G)|$ (asymptotically $1$ for typical $G(n, m)$).
  3. **Missing methodological details for $n = 12, \dots, 20$.** The text omits (i) the window $w$ used for $n \ge 12$, (ii) the sample size and Monte Carlo uncertainty for $\log_{10} H(n)$, and (iii) how $R(G)$ itself was evaluated at $n = 16, 18, 20$ (the $O(3^n)$ subset recursion of `half.c` requires $3^{20} \approx 3.5 \times 10^9$ operations per graph; if $R(G)$ was instead estimated by Monte Carlo, the estimation noise smears the distribution of $R$ and biases $P_m(|R - 1/2| < w)$).
     * *Fix:* State the window $w$, sample count (or error bar), and algorithm used to evaluate $R(G)$ in `heur.c` for $n = 12, \dots, 20$.
  4. **Unsubstantiated empirical claim about 2-adic valuation.** The claim "and the 2-adic valuation of $N$ over non-bipartite graphs is far from geometric" is asserted with no supporting data, statistic, or reference, and does not even specify the direction of the bias (heavier upper tail vs. lighter tail). Proposition 6 alone accounts for at most a factor of $2$ (matching the $n = 11, \delta \ge 3$ ratio $43/19.1 \approx 2.25$), whereas at $n = 7, 8, 9$ the true counts $1, 1, 2$ are also subject to large small-sample variance and window-$w$ sensitivity.
     * *Fix:* Either provide the measured 2-adic distribution/factor from the census or remove the unsubstantiated claim, attributing the excess conservatively to Proposition 6 (factor 2), possible higher 2-adic bias, and small-sample variance at $n \le 10$.
  5. **Notation inconsistency.** Uses `Σ_G`, `Σ_m`, `C(C(n,2), m)` instead of the `sum` notation used elsewhere.
     * *Fix:* Align notation with the rest of the note.

---

## 4. Section 5 — Conclusion ("What remains open")

**Verdict: FIXABLE**

* **Outdated bound cited.** Cites only Corollary 3's $\bar{d} \ge \log_2 n - 0.33$, ignoring Theorem 2''s improvement $\bar{d} \ge \log_2 n - 0.15$ for $\delta \ge 3$ (or for all $n \ge 4$ if the sharpening in Section 2.3 is adopted).
  * *Fix:* Mention Theorem 2' alongside Corollary 3 (e.g. "$\bar{d} \ge \log_2 n - 0.33$, and $\bar{d} \ge \log_2 n - 0.15$ when $\delta \ge 3$").
* **Non-standard terminology ("dense").** Calling $\bar{d} \ge \log_2 n - 0.33$ "dense" conflicts with standard graph-theoretic usage (where dense means $\bar{d} = \Theta(n)$); $\bar{d} = \Omega(\log n)$ is sparse with diverging average degree.
  * *Fix:* Replace "must be dense in the sense $\bar{d} \ge \log_2 n - 0.33$" with "must have average degree growing at least as $\log_2 n - 0.33$".
* **Ambiguous and inaccurate reference ("the heuristic in Remark (1)").** There are two Remarks numbered `(1)` (in Section 2 and in Section 2b). Moreover, Section 2, Remark (1) predicts only the *location* of half graphs ($\mu \approx \ln 2$), not their *existence* for every $n \ge 7$.
  * *Fix:* Remove "and the heuristic in Remark (1)" from the existence evidence (or qualify it as "Section 2, Remark (1)" and state accurately what it predicts).
* **Unintroduced asymptotic claim ("super-exponentially growing heuristic $H(n)$").** Section 4 only lists six numerical values of $\log_{10} H(n)$ without deriving or pointing out super-exponential growth.
  * *Fix:* Briefly note in Section 4 (either from the increasing increments of $\log_{10} H(n)$ or the heuristic scaling $\ln H(n) \approx n (\ln n)^2$) why $H(n)$ grows super-exponentially, or write "rapidly growing heuristic $H(n)$" in Section 5.
* **Typographical inconsistency.** Uses Unicode `≥` (`d̄ ≥ log2 n - 0.33`) alongside ASCII `>=` (`n >= 7`) in the same sentence.
  * *Fix:* Replace `≥` with `>=` (or unify relational operators throughout).

---

## 5. Authorship and Referees Paragraph

**Verdict: FIXABLE**

* **Overclaim on independent verification of v0.2.0 computations.** "the computations of v0.2.0 are checked with independent counters, not refereed" overstates what was checked: `frontier.py` and `brute.c` independently verify only the **positive hits** (the 43 graphs on $n = 11$ and the $n = 12$ example, plus $n = 7$ exhaustively for `frontier.py`), NOT the completeness of the 577,050,190-graph $n = 11$ census, the prefilter on $n = 11$, the gluing search, or `heur.c`.
  * *Fix:* Change to "the positive examples found in v0.2.0 are confirmed by independent counters; the exhaustive $n = 11$ ($\delta \ge 3$) census, prefilter, gluing search, and heuristic sampler were not independently re-implemented or refereed."
* **Inconsistent and opaque referee attribution.** Elsewhere the referee is called `the referee (Fable)` / `the referee Fable`; here it is `Fable 5.2`, without stating whether `Fable 5.2` is an AI model/agent (unlike the transparent disclosure of `Claude Code agents`), which risks misleading readers into treating it as human peer review.
  * *Fix:* State explicitly what `Fable 5.2` is (e.g. an AI/LLM referee) and use a consistent name throughout.
* **Incomplete scope and minor punctuation inconsistencies.** Says `v0.2.0 additions (Section 2b)` without clarifying whether Summary items 4–5 and Section 5 were included; mixes `(fresh context)` and `, fresh context,` in the same sentence; cites local path `reviews/fable-2.md` without indicating where the archive/repository is hosted.
  * *Fix:* Harmonise punctuation, state the exact refereed scope, and add a repository/archive note if intended as a standalone preprint.

---

## Numbered List of Required Fixes

1. **[MAJOR] Summary item 5 — missing hypotheses:** Add "for connected $G$" to "$N(G)$ is odd iff $G$ is bipartite"; add "for $n \ge 2$" to "$R(G) \le \exp(-\mu + \lambda)$"; specify "for a half graph" before the $\mu \le \ln 2 / (1 - \delta 2^{-\delta})$ bound.
2. **[MAJOR] Section 4 ($n = 11$ prefilter) — rigor of arithmetic and bound specification:** State explicitly whether $L$ and $U$ are evaluated in exact integer/dyadic arithmetic or in floating point with a proved guard interval; specify that $L$ is the **second-order** Bonferroni bound (valid for $n \ge 3$), note that $1/2 \in [L, U]$ tests $P(\text{disconnected}) = 1 - R(G) = 1/2$, and specify how $U$ is computed.
3. **[MAJOR] Section 4 ($n = 12$ example) — Markdown backtick corruption:** Fence `` ``KuX}BEVKci`_`` `` in double backticks so its internal backtick does not corrupt the graph6 string and invert inline code spans in the rest of the paragraph.
4. **[MAJOR] Section 4 (gluing search) — division by zero and false $G_2 = K_2$ claim:** Write $c(1 + 2b_2) = 1 - b$ (restricting to $c > 0$ / connected $H$ before dividing by $c$, and noting $|V(H)| \ge 3$ to exclude the trivial solution $H = \overline{K_2}$); explicitly exclude $G_2 = K_2$ (state $n(G_2) \ge 3$), since $G_2 = K_2$ matches $H = G - e$ for every half graph $G$ on $\le 10$ vertices; rephrase "only produced the triangle, i.e. Consequence (iii) again" to "only matched $G_2 = K_3$, i.e. the adjacent-neighbours case of Consequence (iii)".
5. **[MAJOR] Section 4 (heuristic $H(n)$) — undefined $\rho_G$, automorphism mismatch, and missing $n \ge 12$ method:** Define $\rho_G$ (or rewrite $H_w(n)$ explicitly with the window indicator and domain of summation); acknowledge the $1/|\mathrm{Aut}(G)|$ discrepancy between the unlabelled census sum and the $1/n!$ labelled-graph estimator; report the window $w$, sample size/uncertainty, and $R(G)$ evaluation method used for $n = 12, \dots, 20$; either substantiate or weaken the unbacked claim that $v_2(N)$ is "far from geometric".
6. **[MAJOR] Authorship/Referees paragraph — overclaim on verification:** Clarify that independent counters verify only the positive hits (the 43 $n = 11$ graphs and the $n = 12$ example), not the negative census/prefilter, gluing search, or heuristic sampler.
7. **[MINOR] Theorem 2'(b) proof — monotonicity domain:** Change "The function $d \mapsto d 2^{-d}$ is non-increasing for $d \ge 1$" to "for integers $d \ge 1$" (or "for $d \ge 2$").
8. **[MINOR] Theorem 2', Remark (2) — missing $n \ge 4$ hypothesis:** Change "when $\delta \ge 3$ or $n_2 \le 2$" to "when $\delta \ge 3$, or when $n \ge 4$ and $n_2 \le 2$".
9. **[MINOR] Theorem 2' — symbol clash and undefined $\delta(v)$:** Replace the undefined incident-edge notation `δ(v)` with a defined symbol such as $E(v)$ so it does not collide with minimum degree $\delta$; replace $D$ with $\Delta$ in Remark (1).
10. **[MINOR] Proposition 6 — undefined rank:** Define $r(F) = n - c(F)$ in the proof.
11. **[MINOR] Lemma 7 and thread remark — loops, forward references, wording:** Clarify in Notation or Lemma 7 that self-loops created by identifying $x = y$ (when $xy \in E(G)$) do not affect $R$; resolve the forward references to Lemma 4 and Section 3's `type`/`c`/`b`; tighten the wording of "a path whose $k \ge 2$ internal vertices all have degree 2".
12. **[MINOR] Summary item 5 — upper bound rounding and limit:** Replace `(1.109 at δ = 3, tending to ln 2)` with `(< 1.1091 at δ = 3, tending to ln 2 as δ -> infinity)`.
13. **[MINOR] Section 4 opening sentence and 64-bit justification:** Reconcile `All counts are exact (128-bit integers)` with `census.c` (64-bit) and `frontier.py` (Python integers); justify 64-bit safety for $n \le 11$ ($m \le 55 \implies 2^m \le 2^{55} < 2^{63}$) and for the $n = 12$ example ($m = 30$); clarify `60 classes`; fix "11-vertex networks" to "11-vertex graphs" in the $n = 12$ bullet.
14. **[MINOR] Cross-section staleness:** Update Section 2, Remark (1) for the v0.2.0 dataset ($n \le 12$); add `(v0.1 list)` to the `848 edge-contexts` bullet and change "and $n = 12$" to "and the $n = 12$ example" in the gluing bullet; unify version tagging in Summary items 4–5.
15. **[MINOR] Section 5 — precision, reference, and typography:** Mention Theorem 2''s bound alongside Corollary 3; replace "dense" with "average degree at least $\log_2 n - 0.33$"; disambiguate or remove "the heuristic in Remark (1)"; justify or soften "super-exponentially growing"; replace Unicode `≥` with `>=`.
16. **[MINOR] Global notation & Referees attribution:** Unify ASCII/Unicode math (`mu`/`μ`, `lambda`/`λ`, `delta`/`δ`, `sum`/`Σ`, `deg v`/`d_v`); disclose clearly what `Fable 5.2` is and harmonise punctuation/scope in the Referees paragraph.

---

## Overall Verdict

**FIXABLE (MAJOR REVISIONS REQUIRED).** The core proofs in Section 2b (Proposition 6, Lemma 7, Theorem 2') are mathematically sound aside from small local gaps and notation errors (and Theorem 2'(c) can in fact be sharpened to eliminate the $n_2/20$ term). However, Summary item 5 omits required hypotheses making two summary claims false as stated, the gluing-search paragraph contains a division-by-zero gap and a false exclusion of $G_2 = K_2$, the $n = 12$ graph6 string breaks Markdown rendering, and the prefilter, heuristic $H(n)$, and independent-verification claims require concrete rigor and methodological fixes before v0.2.0 is acceptable.
