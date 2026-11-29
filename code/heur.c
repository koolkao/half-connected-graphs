/* heur.c: heuristic expected number of half graphs on n vertices,
   H(n) = (1/n!) sum_m C(C(n,2),m) * P_m(G(n,m) 2-connected and |R-1/2| < w) * 2^{-m} / (2w),
   i.e. "N(G) behaves like a uniform integer near 2^{m-1}". P_m by sampling K graphs per m; R by Monte Carlo
   with T random subgraphs (n >= 12) or exactly (subset recursion, n <= 11).
   data/heuristic_counts.txt: heur n 2000 4000 0.03 7 for n = 11, 12, 13, 14, 16, 18, 20, 24, 28.
   Usage: heur n K T w seed. Prints per-m log10 contributions and total log10 H(n). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
typedef unsigned long long u64;
static u64 rs; static inline u64 rnd(void){rs^=rs<<13;rs^=rs>>7;rs^=rs<<17;return rs;}
static int n, eu[2000], ev[2000], par[64];
static int fnd(int x){while(par[x]!=x){par[x]=par[par[x]];x=par[x];}return x;}
static u64 adjm[64];
static int connected_without(int skip,int m){ for(int i=0;i<n;i++)par[i]=i; int comps=n-(skip>=0);
  for(int e=0;e<m;e++){if(eu[e]==skip||ev[e]==skip)continue;int a=fnd(eu[e]),b=fnd(ev[e]);if(a!=b){par[a]=b;comps--;}}
  return comps==1;}
static u64 Nc[1<<14]; static int E[1<<14]; static int adj[16];
static double exactR(int m){int F=1<<n; memset(adj,0,sizeof adj); for(int e=0;e<m;e++){adj[eu[e]]|=1<<ev[e];adj[ev[e]]|=1<<eu[e];}
  E[0]=0;for(int S=1;S<F;S++){int v=__builtin_ctz(S);E[S]=E[S&~(1<<v)]+__builtin_popcount(adj[v]&S&~(1<<v));}
  for(int S=1;S<F;S++){int v=__builtin_ctz(S);int R=S&~(1<<v);if(!R){Nc[S]=1;continue;}u64 t=1ULL<<E[S];
   for(int sub=(R-1)&R;;sub=(sub-1)&R){int T=sub|(1<<v);t-=Nc[T]<<E[S&~T];if(!sub)break;}Nc[S]=t;}
  return ldexp((double)Nc[F-1],-m);}
int main(int argc,char**argv){ n=atoi(argv[1]); int K=atoi(argv[2]), T=atoi(argv[3]); double w=atof(argv[4]); rs=atoll(argv[5])*0x9E3779B97F4A7C15ULL+1;
  int np=n*(n-1)/2; int pu[2000],pv[2000],k=0; for(int j=1;j<n;j++)for(int i=0;i<j;i++){pu[k]=i;pv[k]=j;k++;}
  double lnfact=lgamma(n+1.0); double tot=0; /* in units of 10^0, accumulate via logs */
  double best=-1e300; double logs[2000]; int ms[2000],nm=0;
  int mlo=n, mhi=np; 
  for(int m=mlo;m<=mhi;m++){ int hit=0, idx[2000];
    for(int r=0;r<K;r++){ for(int i=0;i<np;i++)idx[i]=i;
      for(int i=0;i<m;i++){int j=i+rnd()%(np-i);int t=idx[i];idx[i]=idx[j];idx[j]=t;eu[i]=pu[idx[i]];ev[i]=pv[idx[i]];}
      if(!connected_without(-1,m))continue; int ok=1; for(int v=0;v<n&&ok;v++)if(!connected_without(v,m))ok=0; if(!ok)continue;
      double R;
      if(n<=11) R=exactR(m);
      else { int c=0; for(int s=0;s<T;s++){ for(int i=0;i<n;i++)par[i]=i; int comps=n; u64 bits=0;
          for(int e=0;e<m;e++){ if((e&63)==0)bits=rnd(); if(bits>>(e&63)&1){int a=fnd(eu[e]),b=fnd(ev[e]);if(a!=b){par[a]=b;comps--;}}}
          c+=(comps==1);} R=(double)c/T; }
      if(fabs(R-0.5)<w)hit++; }
    if(hit==0){ if(m>mlo+5 && nm>0 && logs[nm-1]<best-8)break; continue; }
    double lg = lgamma(np+1.0)-lgamma(m+1.0)-lgamma(np-m+1.0) + log((double)hit/K) - m*log(2.0) - log(2*w) - lnfact;
    ms[nm]=m; logs[nm]=lg/log(10.0); if(logs[nm]>best)best=logs[nm]; nm++; }
  for(int i=0;i<nm;i++) tot+=pow(10.0,logs[i]-best);
  printf("n=%d log10H=%.3f  (peak m=%d)\n",n,best+log10(tot), nm?ms[0]:0);
  for(int i=0;i<nm;i++)if(logs[i]>best-3)printf("  m=%d log10=%.3f\n",ms[i],logs[i]);
}
