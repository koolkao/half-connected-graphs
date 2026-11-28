import sys
def g6(n,adj):
    bits=[]
    for j in range(1,n):
        for i in range(j): bits.append(1 if j in adj[i] else 0)
    while len(bits)%6: bits.append(0)
    return chr(n+63)+''.join(chr(63+int(''.join(map(str,bits[k:k+6])),2)) for k in range(0,len(bits),6))
N=int(sys.argv[1])
for code in range(1<<(N-1)):
    if not (code>>(N-2))&1: continue  # last vertex dominating (connected)
    adj=[set() for _ in range(N)]
    for v in range(1,N):
        if code>>(v-1)&1:
            for u in range(v): adj[u].add(v); adj[v].add(u)
    print(g6(N,adj))
