"""addw.py: read lines 'g6 s t ...'; output graph6 of G + new vertex adjacent to s and t."""
import sys
sys.path.insert(0, __file__.rsplit('/',1)[0])
from brute import g6
def enc(n,E):
    S=set(map(tuple,map(sorted,E))); bits=[]
    for j in range(1,n):
        for i in range(j): bits.append(1 if (i,j) in S else 0)
    while len(bits)%6: bits.append(0)
    return chr(n+63)+''.join(chr(63+int(''.join(map(str,bits[k:k+6])),2)) for k in range(0,len(bits),6))
for l in sys.stdin:
    f=l.split(); n,E=g6(f[0]); s,t=int(f[1]),int(f[2])
    print(enc(n+1,E+[(s,n),(t,n)]))
