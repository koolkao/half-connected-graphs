/* census.c (run 2): read graph6 (n <= 16), print every graph with N_conn(G) == 2^{m-1}.
   Exact count: subset recursion N(S) = 2^{e(S)} - sum_{v in T subsetneq S} N(T) 2^{e(S\T)}, v = min S,
   arithmetic mod 2^64 (exact since N <= 2^m, m <= 63 checked).
   Rigorous prefilter (D = 1 - R = P(G_{1/2} disconnected); events C_S = "S is a component"):
     U = sum_{1<=|S|<=floor(n/2)} P(C_S) = E[# components of size <= n/2] >= D   (smallest component <= n/2)
     L = sum_{|S|<=2} P(C_S) - sum_{S,T disjoint, |S|,|T|<=2} P(C_S & C_T) <= P(some comp of size<=2) <= D
   P(C_S) = N(S) 2^{-e(S)} 2^{-|delta(S)|}. Graphs with U < 1/2 or L > 1/2 are skipped (with 1e-9 margin).
   -nofilter: compute every graph exactly.  stderr: counts. */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
typedef unsigned long long u64;
static int n,m,adj[16],deg[16];
static u64 Nc[1<<16]; static int E[1<<16]; static int order_[1<<16];
int main(int argc,char**argv){ int nofilter=argc>1&&!strcmp(argv[1],"-nofilter");
  char line[256]; long g=0,h=0,pass=0,lowU=0,highL=0; double heur=0; long near=0;
  while(fgets(line,sizeof line,stdin)){int len=strlen(line);while(len&&(line[len-1]<63))line[--len]=0;
    if(!len)continue; n=line[0]-63; if(n<2||n>16){fprintf(stderr,"bad n\n");return 1;}
    memset(adj,0,sizeof adj); m=0; int bit=0; const char*p=line+1;
    for(int j=1;j<n;j++)for(int i=0;i<j;i++){int b=((p[bit/6]-63)>>(5-bit%6))&1;bit++;if(b){adj[i]|=1<<j;adj[j]|=1<<i;m++;}}
    if(m>63){fprintf(stderr,"m>63\n");return 1;}
    for(int i=0;i<n;i++)deg[i]=__builtin_popcount(adj[i]);
    g++; int F=1<<n; E[0]=0;
    for(int S=1;S<F;S++){int v=__builtin_ctz(S);E[S]=E[S&~(1<<v)]+__builtin_popcount(adj[v]&S&~(1<<v));}
    int half=n/2;
    /* phase 1: sets of size <= half */
    for(int S=1;S<F;S++){int pc=__builtin_popcount(S); if(pc>half)continue;
      int v=__builtin_ctz(S); int R=S&~(1<<v); if(!R){Nc[S]=1;continue;}
      u64 tot=1ULL<<E[S];
      for(int sub=(R-1)&R;;sub=(sub-1)&R){int T=sub|(1<<v); tot-= Nc[T]<<E[S&~T]; if(!sub)break;}
      Nc[S]=tot;}
    if(!nofilter){
      double U=0; int small[200],ns=0; double ps[200];
      for(int S=1;S<F;S++){int pc=__builtin_popcount(S); if(pc>half||!Nc[S])continue;
        int sd=0; for(int x=S;x;x&=x-1)sd+=deg[__builtin_ctz(x)];
        int cut=sd-2*E[S]; double P=ldexp((double)Nc[S],-(E[S]+cut)); U+=P;
        if(pc<=2){small[ns]=S;ps[ns]=P;ns++;}}
      double L=0; for(int i=0;i<ns;i++)L+=ps[i];
      for(int i=0;i<ns;i++)for(int j=i+1;j<ns;j++){int S=small[i],T=small[j]; if(S&T)continue;
        int eST=0; for(int x=S;x;x&=x-1)eST+=__builtin_popcount(adj[__builtin_ctz(x)]&T);
        /* P(C_S & C_T) = P(C_S) P(C_T) 2^{e(S,T)} (shared cut edges counted once) */
        L-=ps[i]*ps[j]*ldexp(1.0,eST);}
      if(U<0.5-1e-9){lowU++;continue;}
      if(L>0.5+1e-9){highL++;continue;}
    }
    pass++;
    for(int S=1;S<F;S++){int pc=__builtin_popcount(S); if(pc<=half)continue;
      int v=__builtin_ctz(S); int R=S&~(1<<v);
      u64 tot=1ULL<<E[S];
      for(int sub=(R-1)&R;;sub=(sub-1)&R){int T=sub|(1<<v); tot-= Nc[T]<<E[S&~T]; if(!sub)break;}
      Nc[S]=tot;}
    { double Rv=ldexp((double)Nc[F-1],-m); if(fabs(Rv-0.5)<0.02){near++; heur+=ldexp(1.0,-m)/0.04;} }
    if(Nc[F-1]==(1ULL<<(m-1))){h++;printf("%s %d %d\n",line,n,m);fflush(stdout);}
  }
  fprintf(stderr,"graphs=%ld pass=%ld skipU=%ld skipL=%ld half=%ld near=%ld heur=%.6g\n",g,pass,lowU,highL,h,near,heur);}
