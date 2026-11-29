"""frontier.py: independent exact counter of connected spanning subgraphs N(G) (vertex-frontier DP over set partitions,
Python big integers). Algorithm unrelated to the subset recursion of census.c/half.c. Usage: frontier.py < graph6 lines.
Prints g6 n m N and HALF if N == 2^(m-1)."""
import sys
def parse(s):
    n=ord(s[0])-63; bits=[]
    for ch in s[1:]:
        v=ord(ch)-63; bits+=[(v>>(5-i))&1 for i in range(6)]
    adj=[set() for _ in range(n)]; k=0; m=0
    for j in range(1,n):
        for i in range(j):
            if bits[k]: adj[i].add(j); adj[j].add(i); m+=1
            k+=1
    return n,adj,m
def order(n,adj):
    # greedy: next vertex = one with most processed neighbours (ties: fewest new frontier)
    done=[]; S=set()
    while len(done)<n:
        best=max((v for v in range(n) if v not in S), key=lambda v:(len(adj[v]&S), -len(adj[v]-S)))
        done.append(best); S.add(best)
    return done
def canon(lab):
    mp={}; return tuple(mp.setdefault(x,len(mp)) for x in lab)
def count(n,adj):
    od=order(n,adj); pos={v:i for i,v in enumerate(od)}
    active=[]            # list of active vertices (ordered)
    states={():1}        # partition labels of active vertices -> count
    for i,v in enumerate(od):
        back=[u for u in adj[v] if pos[u]<i]
        idx=[active.index(u) for u in back]
        new={}
        for lab,c in states.items():
            # choose subset of back edges
            for mask in range(1<<len(back)):
                lab2=list(lab)+[max(lab,default=-1)+1]  # v gets fresh label
                vl=lab2[-1]
                for j in range(len(back)):
                    if mask>>j&1:
                        a=lab2[idx[j]]; b=vl
                        if a!=b:
                            lab2=[b if x==a else x for x in lab2]
                key=tuple(lab2)
                new[key]=new.get(key,0)+c
        act2=active+[v]
        # retire vertices with no unprocessed neighbours
        keep=[j for j,u in enumerate(act2) if any(pos[w]>i for w in adj[u])]
        last=(i==n-1)
        states={}
        for lab,c in new.items():
            kl=[lab[j] for j in keep]
            closed=set(lab)-set(kl)   # components with no active vertex left
            if closed:
                if last and len(set(lab))==1: pass
                elif not last: continue   # a finished component while vertices remain -> disconnected
                else: continue
            key=canon(kl)
            states[key]=states.get(key,0)+c
        active=[act2[j] for j in keep]
    return states.get((),0)
for line in sys.stdin:
    g=line.split()[0]; n,adj,m=parse(g)
    N=count(n,adj) if n>1 else 1
    print(g,n,m,N,"HALF" if N==2**(m-1) else "no"); sys.stdout.flush()
