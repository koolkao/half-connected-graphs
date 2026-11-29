/* bpairs.c: for each graph6 on stdin print, for every pair s<t: g6 s t [st in E] m C B
   C = N_conn(G), B = #edge subsets with exactly two components separating s and t. Exact mod 2^64 (m <= 62). */
#include <stdio.h>
#include <string.h>
typedef unsigned long long u64;
static int n,m,adj[16]; static u64 Nc[1<<16]; static int E[1<<16];
int main(){char line[256];
 while(fgets(line,sizeof line,stdin)){int len=strlen(line);while(len&&line[len-1]<63)line[--len]=0;char*sp=strchr(line,' ');if(sp)*sp=0;if(!line[0])continue;
  n=line[0]-63;memset(adj,0,sizeof adj);m=0;int bit=0;
  for(int j=1;j<n;j++)for(int i=0;i<j;i++){int b=((line[1+bit/6]-63)>>(5-bit%6))&1;bit++;if(b){adj[i]|=1<<j;adj[j]|=1<<i;m++;}}
  int F=1<<n;E[0]=0;for(int S=1;S<F;S++){int v=__builtin_ctz(S);E[S]=E[S&~(1<<v)]+__builtin_popcount(adj[v]&S&~(1<<v));}
  for(int S=1;S<F;S++){int v=__builtin_ctz(S);int R=S&~(1<<v);if(!R){Nc[S]=1;continue;}u64 tot=1ULL<<E[S];
   for(int sub=(R-1)&R;;sub=(sub-1)&R){int T=sub|(1<<v);tot-=Nc[T]<<E[S&~T];if(!sub)break;}Nc[S]=tot;}
  for(int s=0;s<n;s++)for(int t=s+1;t<n;t++){int rest=(F-1)&~(1<<s)&~(1<<t);u64 B=0;
   for(int sub=rest;;sub=(sub-1)&rest){int X=sub|(1<<s);B+=Nc[X]*Nc[(F-1)&~X];if(!sub)break;}
   printf("%s %d %d %d %d %llu %llu\n",line,s,t,(adj[s]>>t)&1,m,Nc[F-1],B);}}}
