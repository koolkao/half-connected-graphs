/* gad.c: for each graph (graph6 on stdin), each hole edge e'=(a,b), each terminal pair (s,t):
   compute integer counts over the 2^{m-1} subsets of the other edges:
   C1 = #(K/e' connected), D1 = #(K/e' two comps separating s,t), C2 = #(K-e' connected), D2 = #(K-e' 2 comps s|t).
   Print hits with (W-C1)(W-D2) == C2*D1 (eigenvalue 1), W = 2^{m-1}. */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#define MAXN 12
int n,m,eu[64],ev[64];
static int par[MAXN];
static int fd(int x){while(par[x]!=x){par[x]=par[par[x]];x=par[x];}return x;}
int main(int argc,char**argv){
  char line[256]; int hits=0; long graphs=0;
  while(fgets(line,sizeof line,stdin)){
    int len=strlen(line); while(len&&(line[len-1]=='\n'||line[len-1]=='\r'))line[--len]=0;
    n=line[0]-63; int bit=0; m=0; const char*p=line+1;
    for(int j=1;j<n;j++)for(int i=0;i<j;i++){int byte=(p[bit/6]-63);int b=(byte>>(5-bit%6))&1;bit++;if(b){eu[m]=i;ev[m]=j;m++;}}
    graphs++;
    for(int h=0;h<m;h++){
      int a=eu[h],b=ev[h]; int oth[64],k=0; for(int i=0;i<m;i++)if(i!=h)oth[k++]=i;
      long long W=1LL<<k;
      static long long C1,C2,D1[MAXN][MAXN],D2[MAXN][MAXN];
      C1=C2=0; memset(D1,0,sizeof D1); memset(D2,0,sizeof D2);
      for(long long S=0;S<W;S++){
        for(int i=0;i<n;i++)par[i]=i; int comps=n;
        for(int i=0;i<k;i++)if(S>>i&1){int x=fd(eu[oth[i]]),y=fd(ev[oth[i]]);if(x!=y){par[x]=y;comps--;}}
        int ra=fd(a),rb=fd(b); int same=(ra==rb);
        if(comps==1)C2++;
        if(comps==2){ /* K-e' two comps: pairs s,t in different comps */
          int r0=fd(0); for(int s=0;s<n;s++)for(int t=s+1;t<n;t++) if((fd(s)==r0)!=(fd(t)==r0)) D2[s][t]++;
        }
        int cc=comps-(same?0:1);
        if(cc==1)C1++;
        if(cc==2){ /* contracted: merge a,b */
          if(!same)par[ra]=rb; int r0=fd(0);
          for(int s=0;s<n;s++)for(int t=s+1;t<n;t++) if((fd(s)==r0)!=(fd(t)==r0)) D1[s][t]++;
        }
      }
      for(int s=0;s<n;s++)for(int t=s+1;t<n;t++){
        __int128 L=(__int128)(W-C1)*(W-D2[s][t]), R=(__int128)C2*D1[s][t];
        if(L==R && D1[s][t]+D2[s][t]>0){hits++; printf("%s hole=%d-%d s=%d t=%d W=%lld C1=%lld D1=%lld C2=%lld D2=%lld\n",line,a,b,s,t,W,C1,D1[s][t],C2,D2[s][t]);}
      }
    }
  }
  fprintf(stderr,"graphs=%ld hits=%d\n",graphs,hits); return 0;}
