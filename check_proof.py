"""Finite checks used in the proof (RESEARCH.md). Standard library only.
K(r) = min{L+t : t>=2, L>=2, t(3L-4) >= r+1+L};  M(r) = r+1+K(r).
usage: check_proof.py"""
from itertools import combinations
def K(r): return min(L+t for t in range(2,r+9) for L in range(2,r+9) if t*(3*L-4)>=r+1+L)
def parts(s,mx,k=None):                    # partitions of s, parts <= mx, (at least k parts)
    def go(s,mx,acc):
        if s==0:
            if k is None or len(acc)>=k: yield tuple(acc)
            return
        if k is not None and len(acc)+s<k: return
        for a in range(min(s,mx),0,-1):
            acc.append(a); yield from go(s-a,a,acc); acc.pop()
    yield from go(s,mx,[])
def bits(p):
    b=1
    for a in p:b|=b<<a
    return b
# A. inequalities on K used for all r, checked directly for r < 200 (proved in the text through K <= 2+ceil((r+9)/5))
for r in range(2,200):
    k=K(r)
    b=2+-(-(r+9)//5)
    assert k<=b and (r<14 or 2*k<=r) and 3*k<=r+14 and (r<7 or 3*k<=r+11) and (r<15 or 3*k<=r+8) and (r<22 or 3*k<=r+5)
left1=[];left2=[]
# B. Step 1 for 8<=r<=13: sizes summing to 2r+2, at least r+2-K parts, all <= r+2  => a subset sum in {r,r+1,r+2}
for r in range(8,14):
    c=0
    for p in parts(2*r+2,r+2,r+2-K(r)):
        c+=1
        if not bits(p)>>r&7: left1.append((r,p))
    print('step 1, r =',r,'K =',K(r),':',c,'multisets')
# C. Step 3, C a tree (t=-1) or unicyclic (t=0), 8<=r<=21, only when the others do not reach every sum
for r in range(8,22):
    k=K(r);n=0
    for t in(-1,0):
        for L in range(2,k-t):
            N=r+1+L;T=r+1-L;q=r+2-k+t
            oth=[bits(p) for p in parts(T,T,max(q,0))]
            oth=sorted({o for o in oth if o!=(2<<T)-1})
            if not oth: continue
            # tree: a centroid v leaves parts <= N/2 (total N-1); a second vertex may be any end vertex, so a subset sum r or r+1 is enough
            # unicyclic: two vertices leave parts <= N/2 (total N-2); a subset sum r is needed
            cs={bits(p) for p in parts(N-1 if t<0 else N-2,N//2)}
            for o in oth:
                for c in cs:
                    n+=1; s=0
                    for a in range(T+1):
                        if o>>a&1: s|=c<<a
                    if not (s>>r&(3 if t<0 else 1)): left2.append((r,t,L,[i for i in range(T+1) if o>>i&1],[i for i in range(N) if c>>i&1]))
    print('step 3, r =',r,':',n,'pairs')
# the four cases left for the hand argument in RESEARCH.md
assert left1==[(8,(6,6,5,1)),(9,(6,6,6,1,1)),(9,(4,4,4,4,4))],left1
assert left2==[(8,-1,2,[0,1,2,5,6,7],[0,5,10])],left2
print('cases left for the hand argument:',left1,left2)
# D. constructions: subdivided Moebius ladder (K4 for t=2) on 2t vertices, checked over every deleted pair
def build(r):
    k=K(r);L,t=min((L,t) for t in range(2,r+9) for L in range(3,r+9) if L+t==k and t*(3*L-4)>=r+1+L)
    N=r+1+L;E=[(i,(i+1)%(2*t)) for i in range(2*t)]+[(i,i+t) for i in range(t)]
    ex=N-2*t;assert 0<=ex<=3*t*(L-2);H=[];v=2*t
    for j,(a,b) in enumerate(E):
        s=min(L-2,ex);ex-=s;w=a
        for _ in range(s):H.append((w,v));w=v;v+=1
        H.append((w,b))
    assert v==N and len(H)==r+1+k and N<=2*r+2;return H
def good(H,r):
    n=2*r+2;adj=[0]*n
    for a,b in H:adj[a]|=1<<b;adj[b]|=1<<a
    for x,y in combinations(range(n),2):
        left=((1<<n)-1)&~(1<<x)&~(1<<y);ss=1
        while left:
            s=left&-left;f=s
            while f:
                v=(f&-f).bit_length()-1;f&=f-1;w=adj[v]&left&~s;s|=w;f|=w
            left&=~s;ss|=ss<<bin(s).count('1')
        if ss>>r&1:return False
    return True
for r in range(2,41):assert good(build(r),r)
print('constructions r = 2..40 ok')
print('r: missing edges M(r):',{r:r+1+K(r) for r in range(2,31)})
