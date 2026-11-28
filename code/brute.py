"""Independent brute-force check: parse graph6, count connected spanning edge subsets (union-find)."""
import sys
def g6(s):
    n=ord(s[0])-63; bits=[]
    for ch in s[1:]:
        v=ord(ch)-63; bits+= [(v>>(5-i))&1 for i in range(6)]
    E=[]; k=0
    for j in range(1,n):
        for i in range(j):
            if bits[k]: E.append((i,j))
            k+=1
    return n,E
def ncon(n,E):
    c=0
    for mask in range(1<<len(E)):
        p=list(range(n))
        def f(x):
            while p[x]!=x: p[x]=p[p[x]]; x=p[x]
            return x
        comps=n
        for i,(a,b) in enumerate(E):
            if mask>>i&1:
                x,y=f(a),f(b)
                if x!=y: p[x]=y; comps-=1
        c+= comps==1
    return c
if __name__=="__main__":
    for l in sys.stdin:
        g=l.split()[0]; n,E=g6(g); c=ncon(n,E); print(g,n,len(E),c,2**(len(E)-1),c==2**(len(E)-1))
