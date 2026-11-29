import sys, math
def parse(s):
    n=ord(s[0])-63; bits=[]
    for ch in s[1:]:
        v=ord(ch)-63; bits += [(v>>(5-i))&1 for i in range(6)]
    E=[];k=0
    for j in range(1,n):
        for i in range(j):
            if bits[k]: E.append((i,j))
            k+=1
    return n,E
for line in sys.stdin:
    g=line.split()[0]; n,E=parse(g); d=[0]*n
    for u,v in E: d[u]+=1; d[v]+=1
    mu=sum(2**-x for x in d); lam=sum(2**(1-d[u]-d[v]) for u,v in E)
    adj2=any(d[u]==2 and d[v]==2 for u,v in E)
    print(g,n,len(E),"mu=%.4f lam=%.4f mu-lam=%.4f  exp(-mu+lam)=%.4f mindeg=%d adj22=%s"%(mu,lam,mu-lam,math.exp(-mu+lam),min(d),adj2))
