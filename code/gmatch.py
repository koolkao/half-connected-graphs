# match network keys (1-b)/c against 1+2*b2 of half-graph pairs
import sys
from fractions import Fraction as Fr
need={}
for l in open(sys.argv[1]):
    g,s,t,a,m,C,B=l.split(); m=int(m)
    need.setdefault(Fr(2**m+2*int(B),2**m),[]).append((g,s,t,int(a)))
hits=0
for f in sys.argv[2:]:
  for l in open(f):
    P,Q,g,s,t,a=l.split(); k=Fr(int(P),int(Q))
    if k in need:
        for (g2,s2,t2,a2) in need[k]:
            if int(a) and a2: continue
            hits+=1; print("MATCH",g,s,t,a,"|",g2,s2,t2,a2)
print("hits",hits,file=sys.stderr)
