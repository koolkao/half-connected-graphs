/* half.c: read graph6, print graphs with N_conn(G) == 2^{m-1}. N_conn by subset recursion O(3^n).
   Counts exact in unsigned __int128 (m <= 120). */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
typedef unsigned __int128 u128;
int n,m,adj[32];
static u128 Nc[1<<16]; static int E[1<<16];
int main(){ char line[512]; long g=0,h=0; double mx=0;
  while(fgets(line,sizeof line,stdin)){int len=strlen(line);while(len&&(line[len-1]<63))line[--len]=0;
    n=line[0]-63; memset(adj,0,sizeof adj); m=0; int bit=0; const char*p=line+1;
    for(int j=1;j<n;j++)for(int i=0;i<j;i++){int b=((p[bit/6]-63)>>(5-bit%6))&1;bit++;if(b){adj[i]|=1<<j;adj[j]|=1<<i;m++;}}
    g++; int F=1<<n; E[0]=0;
    for(int S=1;S<F;S++){int v=__builtin_ctz(S);E[S]=E[S&~(1<<v)]+__builtin_popcount(adj[v]&S&~(1<<v));}
    for(int S=1;S<F;S++){int v=__builtin_ctz(S); u128 tot=(u128)1<<E[S]; int R=S&~(1<<v); if(!R){Nc[S]=1;continue;}
      /* T = {v} ∪ sub, sub ⊊ R */
      for(int sub=(R-1)&R;;sub=(sub-1)&R){int T=sub|(1<<v); tot-= Nc[T]*((u128)1<<E[S&~T]); if(!sub)break;}
      Nc[S]=tot;}
    {double R=(double)Nc[F-1]/ldexp(1.0,m);double mu=0;for(int i=0;i<n;i++)mu+=ldexp(1.0,-__builtin_popcount(adj[i]));if(R>=0.5&&mu>mx){mx=mu;printf("%s R=%.4f mu=%.4f\n",line,R,mu);}}
  }
  fprintf(stderr,"graphs=%ld half=%ld\n",g,h);}
