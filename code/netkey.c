/* netkey.c: for each connected graph6 H on stdin and every pair s<t print  P Q g6 s t [st in E]
   where P/Q = (2^m - B)/C reduced (= (1-b)/c), only when Q is a power of two.
   Gluing H at (s,t) to a half graph G2 at (s2,t2) (simple: not both pairs edges) is a half graph iff
   (1-b)/c = 1 + 2 b2  (R = c1 c2 + c1 b2 + b1 c2 with c2 = 1/2). */
#include <stdio.h>
#include <string.h>
typedef unsigned long long u64;
static int n,m,adj[16]; static u64 Nc[1<<16]; static int E[1<<16];
static u64 gcd(u64 a,u64 b){while(b){u64 t=a%b;a=b;b=t;}return a;}
int main(){char line[256];
 while(fgets(line,sizeof line,stdin)){int len=strlen(line);while(len&&line[len-1]<63)line[--len]=0;if(!len)continue;
  n=line[0]-63;memset(adj,0,sizeof adj);m=0;int bit=0;
  for(int j=1;j<n;j++)for(int i=0;i<j;i++){int b=((line[1+bit/6]-63)>>(5-bit%6))&1;bit++;if(b){adj[i]|=1<<j;adj[j]|=1<<i;m++;}}
  int F=1<<n;E[0]=0;for(int S=1;S<F;S++){int v=__builtin_ctz(S);E[S]=E[S&~(1<<v)]+__builtin_popcount(adj[v]&S&~(1<<v));}
  for(int S=1;S<F;S++){int v=__builtin_ctz(S);int R=S&~(1<<v);if(!R){Nc[S]=1;continue;}u64 tot=1ULL<<E[S];
   for(int sub=(R-1)&R;;sub=(sub-1)&R){int T=sub|(1<<v);tot-=Nc[T]<<E[S&~T];if(!sub)break;}Nc[S]=tot;}
  u64 C=Nc[F-1]; if(!C)continue;
  for(int s=0;s<n;s++)for(int t=s+1;t<n;t++){int rest=(F-1)&~(1<<s)&~(1<<t);u64 B=0;
   for(int sub=rest;;sub=(sub-1)&rest){int X=sub|(1<<s);B+=Nc[X]*Nc[(F-1)&~X];if(!sub)break;}
   u64 P=(1ULL<<m)-B, g=gcd(P,C), Q=C/g; if(Q&(Q-1))continue;
   printf("%llu %llu %s %d %d %d\n",P/g,Q,line,s,t,(adj[s]>>t)&1);}}}
