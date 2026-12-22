"""SAT search (python-sat) for the least number of edges of a good complement on 2r+h vertices; h = 2 is the case of RESEARCH.md.
It finished only for r = 2 and 3 when h = 2 (8 and 9 edges); a line with ">=" is a run stopped by its time limit, not a result."""
import sys,time
from itertools import combinations as C
from pysat.solvers import Solver
from pysat.card import CardEnc
def sep(adj,n,r):
    # find A,B r-sets no edges: choose A by growing; brute with components after deleting D
    h=n-2*r
    for D in C(range(n),h):
        d=sum(1<<x for x in D);left=((1<<n)-1)&~d;comp=[]
        while left:
            s=left&-left;f=s
            while f:
                v=(f&-f).bit_length()-1;f&=f-1;nw=adj[v]&left&~s;s|=nw;f|=nw
            comp.append(s);left&=~s
        re={0:0}
        for c in comp:
            k=bin(c).count('1')
            for a,m in list(re.items()):
                if a+k<=r and a+k not in re:re[a+k]=m|c
        if r in re:
            A=re[r];return A,((1<<n)-1)&~d&~A
def f(r,h,T=50):
    n=2*r+h;E=list(C(range(n),2));V={e:i+1 for i,e in enumerate(E)};t0=time.time();cl=[]
    m=r
    while 1:
        S=Solver('cadical195');
        for c in CardEnc.atmost(list(V.values()),m,top_id=len(E),encoding=6).clauses:S.add_clause(c)
        # symmetry: degrees sorted via nothing; just clauses
        for c in cl:S.add_clause(c)
        while S.solve():
            if time.time()-t0>T:return ('>=',m,None)
            M=S.get_model();adj=[0]*n;ed=[e for e in E if M[V[e]-1]>0]
            for a,b in ed:adj[a]|=1<<b;adj[b]|=1<<a
            s=sep(adj,n,r)
            if not s:return ('=',m,ed)
            A=[i for i in range(n) if s[0]>>i&1];B=[i for i in range(n) if s[1]>>i&1]
            import random
            for _ in range(30):
                p=list(range(n));random.shuffle(p)
                c=[V[tuple(sorted((p[a],p[b])))] for a in A for b in B];cl.append(c);S.add_clause(c)
        m+=1
if __name__=='__main__':
    for r in range(2,6):
        for h in range(0,4):print(r,h,f(r,h,8),flush=True)
