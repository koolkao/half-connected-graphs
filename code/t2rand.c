/* t2rand.c: random search for half graphs on n = k+1 vertices with a degree-2 vertex (Consequence (iii)).
   Usage: t2rand k mlo mhi iters seed.  Samples uniform random graphs H on k vertices with m' in [mlo,mhi] edges,
   keeps connected ones, and for every pair s<t tests 3 N(H) + B(s,t) == 2^{m'+1}, where
   B(s,t) = sum_{X: s in X, t notin X} N(H[X]) N(H[V\X]) (edge subsets with exactly two components, s|t).
   Then G = H + w, N(w) = {s,t}, is a half graph (R = (3c+b)/4). Prints G in graph6. Counts exact mod 2^64 (m'+1 <= 63). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef unsigned long long u64;
static int n,m,adj[20]; static u64 Nc[1<<16]; static int E[1<<16];
static u64 rs; static u64 rnd(void){rs^=rs<<13;rs^=rs>>7;rs^=rs<<17;return rs;}
static void g6(int nn,int*a){char s[64];int k=0;s[k++]=63+nn;int bit=0,cur=0;
  for(int j=1;j<nn;j++)for(int i=0;i<j;i++){cur=(cur<<1)|((a[i]>>j)&1);if(++bit==6){s[k++]=63+cur;bit=0;cur=0;}}
  if(bit){cur<<=(6-bit);s[k++]=63+cur;} s[k]=0; printf("%s\n",s);fflush(stdout);}
int main(int argc,char**argv){ if(argc<6){fprintf(stderr,"usage\n");return 1;}
  n=atoi(argv[1]); int mlo=atoi(argv[2]),mhi=atoi(argv[3]); long it=atol(argv[4]); rs=strtoull(argv[5],0,10)*2654435761ULL+12345;
  int F=1<<n; long conn=0,hits=0; int pu[200],pv[200],np=0; for(int j=1;j<n;j++)for(int i=0;i<j;i++){pu[np]=i;pv[np]=j;np++;}
  for(long r=0;r<it;r++){
    m=mlo+rnd()%(mhi-mlo+1); memset(adj,0,sizeof adj);
    /* random m-subset of pairs: partial Fisher-Yates */
    int idx[200]; for(int i=0;i<np;i++)idx[i]=i;
    for(int i=0;i<m;i++){int j=i+rnd()%(np-i);int t=idx[i];idx[i]=idx[j];idx[j]=t;int e=idx[i];adj[pu[e]]|=1<<pv[e];adj[pv[e]]|=1<<pu[e];}
    /* connectivity */
    int seen=1,fr=1; while(fr){int nf=0;for(int x=fr;x;x&=x-1)nf|=adj[__builtin_ctz(x)];nf&=~seen;seen|=nf;fr=nf;}
    if(seen!=F-1)continue; conn++;
    E[0]=0; for(int S=1;S<F;S++){int v=__builtin_ctz(S);E[S]=E[S&~(1<<v)]+__builtin_popcount(adj[v]&S&~(1<<v));}
    for(int S=1;S<F;S++){int v=__builtin_ctz(S); int R=S&~(1<<v); if(!R){Nc[S]=1;continue;}
      u64 tot=1ULL<<E[S];
      for(int sub=(R-1)&R;;sub=(sub-1)&R){int T=sub|(1<<v); tot-= Nc[T]<<E[S&~T]; if(!sub)break;}
      Nc[S]=tot;}
    u64 target=(1ULL<<(m+1)) - 3*Nc[F-1];
    for(int s=0;s<n;s++)for(int t=s+1;t<n;t++){
      int rest=(F-1)&~(1<<s)&~(1<<t); u64 B=0;
      for(int sub=rest;;sub=(sub-1)&rest){int X=sub|(1<<s); B+=Nc[X]*Nc[(F-1)&~X]; if(!sub)break;}
      if(B==target){ int a[20]; memcpy(a,adj,sizeof(int)*n); a[n]=(1<<s)|(1<<t); a[s]|=1<<n; a[t]|=1<<n; g6(n+1,a); hits++; }
    }
  }
  fprintf(stderr,"iters=%ld connected=%ld hits=%ld\n",it,conn,hits);}
