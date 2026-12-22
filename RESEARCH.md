# Erdős Problem 714: the exact value of ex(2r+2; K_{r,r}) for every r

**Label: partial result (a finite regime, n = 2r+2). It says nothing about the asymptotic question, whether ex(n;K_{r,r}) >> n^(2-1/r).**

## Result
The working report of erdosproblemaday.com on #714 (28 July 2026) proves ex(2r;K_{r,r}) = C(2r,2) - r and ex(2r+1;K_{r,r}) = C(2r+1,2) - (r+2). We do the next case, for all r.

**Theorem.** For every r >= 2, ex(2r+2;K_{r,r}) = C(2r+2,2) - (r+1+K(r)), where

K(r) = min{ L+t : integers t >= 2, L >= 2 with t(3L-4) >= r+1+L }.

**Status of the parts.** r >= 8: written proof below, with small finite checks for r <= 21. r <= 7: complete enumeration by one program, not a proof by hand; for r = 4..7 no second program has confirmed it.

So K(r) = 2 sqrt(r/3) + O(1): the number of missing edges is no longer r + O(1), as it is for n = 2r and 2r+1.

| r | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10 | 11 | 12 | 20 | 30 |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| missing edges r+1+K(r) | 8 | 9 | 10 | 11 | 12 | 14 | 15 | 16 | 17 | 18 | 20 | 29 | 40 |

## Reformulation
Let H be the complement of G, on n = 2r+2 vertices. G contains K_{r,r} iff there are disjoint r-sets A, B with no H-edge between them, that is, iff for some pair D of vertices the component sizes of H-D have a subset sum equal to r. Call H *good* if this never happens. We need the least number of edges of a good H.

## Construction (at most r+1+K edges)
There is a minimiser (L,t) with L >= 3. Indeed L = 2 forces 2t >= r+3, so K >= 2+ceil((r+3)/2), while t = 2 with L = ceil((r+9)/5) >= 3 gives K <= 2+ceil((r+9)/5), which is not larger. Take t least for this L. Put N = r+1+L. Then N <= t(3L-4), and N >= 2t: for t = 2, N >= 6; for t >= 3, N > (t-1)(3L-4) >= 5(t-1) >= 2t. Also N <= 2r+2, since L <= r+1.

Take a 3-connected simple cubic graph on 2t vertices (K4, or the Moebius ladder), and subdivide its 3t edges with N-2t new vertices in all, at most L-2 on each edge. This is possible since 2t+3t(L-2) = t(3L-4) >= N. The result C has N vertices and N+t = r+1+L+t edges. H is C plus 2r+2-N isolated vertices.

Delete two vertices of H. If at most one is in C, C loses at most 1 vertex, because C is 2-connected. If both are in C, the only vertices that can be cut off from the largest part are those strictly between the two on one subdivided edge (3-connectivity; two edges, or a vertex and an edge, do not disconnect a 3-connected cubic graph), so C loses at most (L-2)+2 = L vertices. In all cases a component with at least N-L = r+1 of the 2r remaining vertices is left, so no subset sum is r. H is good.

## Lower bound
The case r <= 7 is computer-assisted, and 8 <= r <= 21 uses small finite checks by computer; r >= 22 uses none. For r <= 7 the bound is a complete enumeration (`enumerate.c`: all graphs without isolated vertices with at most 14 edges, up to isomorphism). Let r >= 8 and suppose H is good with e <= r+K edges.

Let p be the number of components, and c(X) the cyclomatic number of a component X. Then p = n-e+sum c(X) >= r+2-K+sum c(X).

**Bounds on K.** K <= 2+ceil((r+9)/5) (take t = 2), and ceil((r+9)/5) <= (r+13)/5. Hence 3K <= r+14 always, 3K <= r+11 for r >= 7, 3K <= r+8 for r >= 15, 3K <= r+5 for r >= 22, and 2K <= r for r >= 16 (also for r = 14, 15, where K = 7). For r >= 8 also K <= r-1 and 2K-4 <= r. (`check_proof.py` tests these for r < 200.)

**Step 1: H has a component with at least r+3 vertices.** If some union U of components has r+i vertices, 0 <= i <= 2, delete i vertices of U and 2-i of the rest: two r-sets with no edge between them remain, a contradiction. So no subset of the component sizes sums to r, r+1 or r+2. Suppose all sizes are at most r-1. The sum of (size-1) over all components is 2r+2-p <= r+K.
Call sizes >= 4 big; let there be j of them, with sum B, so B-j <= r+K. Put the big ones in two groups, in decreasing order, each into the group with the smaller sum; let s1 <= s2 be the final sums and a the last size put into the second group. If a was one of the first two, s2 = a <= r-1. Otherwise a is at most the third largest size, so a <= (B-4(j-3))/3, and s2 <= (B+a)/2 <= (2(B-j)+6)/3 <= 2(r+K)/3+2 <= r+2 when 2K <= r. So s2 <= r-1. Now add the sizes 1, 2, 3 one at a time to s2: the final sum is 2r+2-s1 >= r+3, and steps of at most 3 cannot jump over r, r+1, r+2. Contradiction. This covers r >= 14.
For 8 <= r <= 13, `check_proof.py` runs over all multisets of sizes. Exactly three have no subset sum in {r,r+1,r+2}: (6,6,5,1) for r = 8, and (6,6,6,1,1) and (4,4,4,4,4) for r = 9. In each, p = n-(r+K), so e <= r+K forces sum c = 0 and H is a forest. Delete a non-leaf vertex of a tree and then one leaf (or isolated vertex) on the larger side:
- (6,6,5,1), tree of 5: what is left of it has a part of size 1, or is (2,2). Groups: 6+1+1 = 8 against 6+3, or 6+2 = 8 against 6+2+1.
- (6,6,6,1,1), a tree of 6: it has a part of size 1, or is (2,3). Groups: 6+1+1+1 = 9 against 6+4, or 6+3 = 9 against 6+2+1+1.
- (4,4,4,4,4), a tree of 4: it has a part of size 1. Groups: 4+4+1 = 9 against 4+4+2.
All contradict that H is good.

**Notation.** Let C be the component of Step 1, |C| = N = r+1+L with L >= 2, and let it have N+t edges (t >= -1). The other q = p-1 components have T = r+1-L vertices in all, and q >= r+2-K+t, since c(C) = t+1. Let x = T-q = sum of (size-1) over them. Then 0 <= x <= K-1-L-t. In particular L+t <= K-1, so L <= K <= r-1 and r >= 2K-4 >= 2L-4.

**Step 2: some pair D in C leaves all components of C-D with at most r vertices.**
*(a)* Look at the block tree of C. Either a vertex v has all components of C-v of size <= N/2, or there is a block Q such that, writing w(u) for the number of vertices attached to C through u in Q (u included), every w(u) <= N/2. (Otherwise every cut vertex and every block points to a neighbour in the block tree on whose side lie more than N/2 vertices; two neighbours would point to each other, which is impossible.) The pieces hanging at u have at most w(u)-1 vertices.
In the first case take v and any other vertex. If Q is a single edge, take its two ends. If Q is a cycle, or more generally whenever a path or cycle of vertices with weights has to be split, take a first vertex and then move the second one until the weight from the first to it, both included, is at least half of the total: the part between has less than N/2 and the part beyond at most N/2 (if the two vertices coincide, take any other as the second). In these cases all parts are at most N/2 <= r (as L <= K <= r-1).
*(b)* Otherwise Q is 2-connected and not a cycle, with excess t' = e(Q)-|Q|, 1 <= t' <= t. Suppose every pair D leaves a component of C-D with at least r+1 = N-L vertices, which is more than N/2. Q is a subdivision of a multigraph with b <= 2t' vertices of degree >= 3 and b+t' edges. Take one of these edges, with ends u, v and total interior weight s, and D = {u,v}. The component with more than N/2 vertices is not hanging at u or v. If it is the interior, then s > N/2 and, splitting along this path as in (a), another pair leaves only parts of size at most N/2, a contradiction. So it lies in the rest, and s+w(u)+w(v) <= L. Add this over the b+t' edges: sum s + sum deg(v)w(v) <= L(b+t'). As w >= 1 and N = sum s + sum w(v), N <= L(b+t') - sum (deg(v)-1) = L(b+t') - 2(b+t') + b = b(L-1)+t'(L-2) <= t'(3L-4) <= t(3L-4).
So t(3L-4) >= r+1+L with L+t <= K-1. If t >= 2 this contradicts the definition of K. If t = 1, then L >= (r+5)/2, so L+t >= (r+7)/2 > K-1 (r >= 8), a contradiction too.

**Step 3: conclusion.** With D from Step 2, the components of C-D have N-2 = r+L-1 vertices in all and each has at most r. Some union of them has between L-1 and r vertices: if the largest has at least L-1, take it; if not, add them one at a time in steps of at most L-2, which cannot jump over that interval because r >= 2L-4.
If the sizes of the other components have every subset sum 0, 1, ..., T = r+1-L, we complete the union to exactly r, and H is not good. That is the case when T >= 3x: at most x of those sizes exceed 1, so at least q-x = T-2x >= x are equal to 1, and no size exceeds x+1. And T >= 3x follows from r+1-L >= 3(K-1-L-t), that is, r >= 3K-4-2L-3t, where L >= 2:
- t >= 2: 3K <= r+14, true. t = 1: 3K <= r+11, true. t = 0: 3K <= r+8, true for r >= 15. t = -1: 3K <= r+5, true for r >= 22.
For t = 0 and t = -1 and the smaller r (8 <= r <= 21), `check_proof.py` runs over all sizes for the other components that miss some sum and all possible component sizes of C-D with parts at most N/2 (for a tree, of C-v, with the second vertex left free, so that a subset sum r or r+1 is enough). There is always a subset sum as needed, except for r = 8, C a tree with C-v = (5,5) and the others (5,1,1). Then delete v and a non-leaf vertex of one of the three trees on 5 vertices: that tree leaves a part of size 1 or (2,2), and 5+1+1+1 = 8 or 5+2+1 = 8. H is not good. This ends the proof.

## Files and checks
- `enumerate.c`: complete enumeration of complements. `./enumerate 14 2 7` gives the minimum 8, 9, 10, 11, 12, 14 for r = 2..7 (about 1 minute). The numbers of graphs with 1, ..., 14 edges, 1, 2, 5, 11, 26, 68, 177, 497, 1476, 4613, 15216, 52944, 193367, 740226, are those of OEIS A000664. With second argument 1 it does n = 2r+1 and gives r+2, as in the report.
- For r = 2 and 3 a separate SAT search, `sat_small.py`, gave the same minimum (8 and 9). For r = 4..7 the minimum rests on `enumerate.c` alone.
- `check_proof.py` (standard library, seconds): the inequalities on K, the finite cases of Steps 1 and 3, and a direct check of the constructions for r = 2..40.
```
clang -O2 -w enumerate.c -o enumerate && ./enumerate 14 2 7
python check_proof.py
```

## Review
A separate AI agent, without access to our reasoning, checked the proof by hand line by line, found it correct for r >= 8 and asked for wording fixes, now made. It ran `check_proof.py` and read `enumerate.c` without running it. It did not make an independent computation.

## Novelty
On 22 December 2026 we found no earlier statement of this value (web, arXiv, GitHub, and no submission on #714 at erdosproblemaday.com). A search miss is not proof of novelty. The bipartite analogue near n = 2t has been studied (Griggs and Ouyang; Balbuena, García-Vázquez, Marcote and Valenzuela), and we did not check those papers in full. We did not read erdosproblems.com.

## Who did what
Question, proof, programs and text by Claude (Anthropic, in Claude Code) working for backlands420. No human has checked the mathematics.
