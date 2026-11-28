### Referee Report

---

#### **Theorem 1** — **CORRECT**
- Since $G$ is a half graph, $n \ge 2$ and $N(G) = 2^{m-1} \ge 1$, so $G$ is connected and $m \ge 1$. Every vertex has degree $\ge 1$, hence every block $B_i$ ($1 \le i \le r$) is either a bridge ($K_2$) or a 2-connected subgraph, giving $|V(B_i)| \ge 2$, $m_i \ge 1$, and $\sum_i m_i = m$.
- The block-cut tree characterization yields $N(G) = \prod_{i=1}^r N(B_i)$ with $N(B_i) \ge 1$. Unique factorization of $2^{m-1}$ forces $N(B_i) = 2^{a_i}$, and $\emptyset$ fails to connect $|V(B_i)| \ge 2$ vertices, so $a_i \le m_i - 1$. Summing gives $m - 1 \le m - r$, hence $r = 1$.

---

#### **Theorem 2** — **CORRECT**
- Using simplicity (from Notation), $n \ge 2$, and $R(G) \ge 1/2 > 0$, $G$ is connected with $\deg v \ge 1$ for all $v$, $\mu > 0$, and $\{G_{1/2}\text{ connected}\} \subseteq \{X = 0\}$, so $\mathbb{P}(X > 0) \le 1 - R(G) \le 1/2$.
- For $u \ne v$, $\mathbb{P}(A_u \cap A_v) = 2^{-\deg u - \deg v}$ when $uv \notin E$ and $2 \cdot 2^{-\deg u - \deg v}$ when $uv \in E$. The ordered-pair expansion of $\mathbb{E}[X^2]$, the identity $\sum_{u \ne v} 2^{-\deg u - \deg v} = \mu^2 - \sum_u 4^{-\deg u}$, the AM–GM bound $2^{-\deg u - \deg v} \le (4^{-\deg u} + 4^{-\deg v})/2$, and the degree counting $\sum_{(u,v): uv \in E} (4^{-\deg u} + 4^{-\deg v})/2 = \sum_u (\deg u) 4^{-\deg u}$ are all exact.
- For integer $d \ge 1$, $(d-1)2^{-d}$ takes values $0, 1/4, 1/4, 3/16, \dots \le 1/4$, giving $\mathbb{E}[X^2] \le \mu^2 + \frac{5}{4}\mu$. Cauchy–Schwarz gives $\mathbb{P}(X > 0) \ge \mu^2 / \mathbb{E}[X^2] \ge \mu / (\mu + 5/4)$, and $\mu/(\mu+5/4) \le 1/2$ yields $\mu \le 5/4$.

---

#### **Corollary 3** — **FIXABLE**
The statements (a)–(d) are all true, and the proofs of (a), (b), and (d) are valid (noting $\log_2(5/4) \approx 0.3219 < 0.33$ for (d)). However, the proof of **(c)** contains two concrete errors:

1. **False inequality for $n < k$:** The proof asserts that every $k$-degenerate graph satisfies $m \le kn - k(k+1)/2$. This is **false when $n < k$** (for example, $K_2$ is $3$-degenerate with $m = 1$, whereas $kn - k(k+1)/2 = 0$; for $k = 4, n = 2$ it yields $m \le -2$).
   - *Fix:* Either handle $n < k$ separately via $m \le \binom{n}{2} < kn$, or observe directly from a $k$-degeneracy ordering that the last vertex has $0$ remaining neighbours, giving $m \le k(n-1) < kn$ for all $n \ge 1, k \ge 1$.
2. **Non-sequitur for planar graphs:** Writing "planar graphs are $5$-degenerate with $\bar{d} < 6$" does not justify $\bar{d} < 6$, since $5$-degeneracy alone only gives $\bar{d} < 10$.
   - *Fix:* Cite Euler's formula ($m \le 3n - 6 < 3n$ for $n \ge 3$, and $m \le 1 < 3n$ for $n = 2$) directly for $\bar{d} < 6$.

---

#### **Lemma 4 (and Consequences (i)–(iv))** — **CORRECT** *(minor wording fix needed in Consequence (ii))*
- **Lemma 4:** Completely sound. Conditioning on $F_H$: if $F_H$ connects $V(H)$ (prob. $c$), connectivity reduces to $L/e$ (including $L = K_2$ via $R(K_1) = 1$); if $F_H$ has two components separating $s, t$ (prob. $b$), connectivity reduces to $L - e$; in all remaining outcomes (either $\ge 3$ components, or $2$ components with $s, t$ in the same one), some component of $F_H$ lies inside $V(H) \setminus \{s, t\}$ and disconnects the whole graph. Keeping parallel edges of $L/e$ independent matches the bijection $E(L/e) \leftrightarrow E(L - e)$.
- **Consequences (i), (iii), (iv):** All algebraically verified:
  - (i) $c = c_1c_2 + c_1b_2 + b_1c_2 = f_1f_2 - b_1b_2$ and $b = b_1b_2$.
  - (iii) Taking $L = K_3$ with $e = st$ gives $R(L/e) = 3/4$ and $R(L - e) = 1/4$, so $R(G) = \frac{3}{4}c + \frac{1}{4}b$, equal to $1/2$ iff $3c + b = 2$.
  - (iv) Deletion–contraction gives $R(G_1/e) = 1 - c_1$, and $c(1 - c_1) + b c_1 = 1/2 \iff (2c - 1)(1 - c_1) = (1 - 2b)c_1$.
- **Minor error in Consequence (ii):** The statement claims identifying $s_1 = s_2$ and $t_1 = t_2$ "gives a half graph iff $b_1 + b_2 = 1/2$ (the result is simple if at most one of $s_i t_i$ is an edge)." Since *half graph* is defined only for **simple** graphs, the "iff" fails when both $s_1 t_1 \in E(G_1)$ and $s_2 t_2 \in E(G_2)$ (where the result is a multigraph with $R = 1/2$, not a simple half graph). Move the "at most one edge" condition into the hypothesis (or state $R = 1/2$ for the glued multigraph).

---

#### **Proposition 5** — **CORRECT** *(minor expositional nits)*
- **Recurrence $\tau(K[e' \leftarrow H]) = M_K \tau(H)$:** Follows from the conditioning argument of Lemma 4 in both coordinates. In particular, when $e'$ joins $s$ and $t$, the event "$F_H$ connects $V(H)$" forces $s$ and $t$ into the same component, matching $b(K/e') = 0$; in the "otherwise" case, a component of $F_H$ disjoint from the endpoints of $e'$ lies in $V(H) \setminus \{s_H, t_H\}$ and therefore contains neither $s$ nor $t$, preventing "exactly two components separating $s$ and $t$".
- **Spectral radius $\rho(M_K) < 1$:** Valid across all cases:
  - $|V(K)| \ge 3 \implies |V(K - e')| \ge 3$ and $|V(K/e')| \ge 2$, so the empty edge set gives $M_{12} + M_{22} < 1$ (hence $M_{12} < 1 - M_{22}$ and $M_{22} < 1$) and $M_{11} < 1$.
  - $M_{21} \le 1 - M_{11}$ holds whether or not $e'$ joins $s, t$, and even when $M_{11} + M_{21} = 1$, strictness of $M_{12} < 1 - M_{22}$ gives $p(1) > 0$.
  - The discriminant $(M_{11} - M_{22})^2 + 4 M_{12} M_{21} \ge 0$ guarantees real roots $\lambda_1 \le \lambda_2$. Since $\lambda_1 + \lambda_2 = M_{11} + M_{22} \in [0, 2)$ and $p(1) = (1 - \lambda_1)(1 - \lambda_2) > 0$, we get $\lambda_1 \le \lambda_2 < 1$ and $\lambda_2 \ge -\lambda_1$, so $\rho(M_K) = \lambda_2 < 1$.
  - By Lemma 4, $R(L[e \leftarrow K^{(i)}]) \le c_i + b_i = O(r^i)$ for every $r > \rho(M_K)$; choosing $r \in (\rho(M_K), 1)$ forces $R < 1/2$ for all large $i$.
- **Minor expositional nits:**
  1. $c_i, b_i$ are not formally defined as $(c_i, b_i) = \tau(K^{(i)})$.
  2. To define the graph sequence $K^{(i)}$ unambiguously (not just its type $\tau$, which is symmetric in $s, t$), $e'$ should carry a fixed orientation.
  3. The deduction "so both are $< 1$ and the larger one is $\rho(M)$" leaves implicit that $\lambda_1 + \lambda_2 \ge 0$ rules out $|\lambda_1| > \lambda_2$ (a one-line justification is worth adding).

---

#### **Additional Concrete Errors Outside Theorem Proofs**
1. **Remark (1) after Corollary 3 — FALSE CLAIM:** The note states *"among all connected graphs with $n \le 8$ and $R(G) \ge 1/2$ the largest $\mu$ is $3/4$ (the triangle)"*. This is **false**: $K_2$ ($n = 2 \le 8$) is connected with $R(K_2) = 1/2 \ge 1/2$ and $\mu(K_2) = 2^{-1} + 2^{-1} = 1 > 3/4$ (and if $n = 1$ is allowed, $K_1$ also has $R(K_1) = 1$ and $\mu(K_1) = 1$). The claim must specify $3 \le n \le 8$.
2. **Summary item 2 — Logical non-sequitur:** *"Every proper minor-closed class contains only finitely many half graphs, **so** an infinite family must have average degree tending to infinity."* Bounded average degree is not a minor-closed property, so the second clause does not follow from the first; it follows from Corollary 3(a).
3. **Section 4 ($n = 11$ search) — Missing justification:** Restricting the search for 11-vertex half graphs with a degree-2 vertex to connected 10-vertex graphs (`geng -c 10`) is valid, because $3c + b = 2$ together with $c + b \le 1$ forces $c \ge 1/2 > 0$ (hence $G - w$ must be connected), but this should be stated explicitly.
4. **Parenthetical after Proposition 5 — Imprecise understatement:** *"Corollary 3 already rules out most such families, since every copy of $K$ contributes vertices of bounded degree."* For simple $K, L, T$ with $|V(K)| \ge 3$, Corollary 3(a) rules out *all* such families (the average degree converges to $2(|E(K)| - 1)/(|V(K)| - 2) = O(1)$ while $n \to \infty$), not merely most.

---

**OVERALL: FIXABLE**
