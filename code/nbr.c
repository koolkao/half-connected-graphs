/* nbr.c r: for each graph6 on stdin (n <= 13), visit every graph within edge-toggle distance <= r; for each
   terminal pair s<t test 3C + D == 2W (then G + w, N(w)={s,t}, is a half graph). Prints g6-of-modified s t. */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
typedef __int128 i128;
static int n,m,adj[32]; static i128 Nc[1<<14]; static int E[1<<14]; static int pu[128],pv[128],np;
static void enc(char*out){int bit=0,k=0;out[k++]=n+63;int acc=0;for(int j=1;j<n;j++)for(int i=0;i<j;i++){acc=(acc<<1)|((adj[i]>>j)&1);bit++;if(bit%6==0){out[k++]=63+acc;acc=0;}}if(bit%6){acc<<=(6-bit%6);out[k++]=63+acc;}out[k]=0;}
static long tested=0;
static void test(void){int F=1<<n;E[0]=0;m=0;for(int i=0;i<n;i++)m+=__builtin_popcount(adj[i]);m/=2;
 for(int S=1;S<F;S++){int v=__builtin_ctz(S);E[S]=E[S&~(1<<v)]+__builtin_popcount(adj[v]&S&~(1<<v));}
 for(int S=1;S<F;S++){int v=__builtin_ctz(S);int R=S&~(1<<v);if(!R){Nc[S]=1;continue;}i128 tot=(i128)1<<E[S];
  for(int sub=(R-1)&R;;sub=(sub-1)&R){int T=sub|(1<<v);tot-=Nc[T]*((i128)1<<E[S&~T]);if(!sub)break;}Nc[S]=tot;}
 i128 W=(i128)1<<m,C=Nc[F-1]; tested++; if(3*C<=W||3*C>2*W)return; /* need d = 2 - 3c in [0,1-c] => 1/2<=c<=2/3 */
 for(int s=0;s<n;s++)for(int t=s+1;t<n;t++){i128 D=0;int rest=(F-1)&~(1<<s)&~(1<<t);
  for(int sub=rest;;sub=(sub-1)&rest){int S=sub|(1<<s);D+=Nc[S]*Nc[(F-1)&~S];if(!sub)break;}
  if(3*C+D==2*W){char g[64];enc(g);printf("%s %d %d %d\n",g,s,t,m);fflush(stdout);}}}
static void rec(int start,int left){test();if(!left)return;for(int i=start;i<np;i++){adj[pu[i]]^=1<<pv[i];adj[pv[i]]^=1<<pu[i];rec(i+1,left-1);adj[pu[i]]^=1<<pv[i];adj[pv[i]]^=1<<pu[i];}}
int main(int argc,char**argv){int r=atoi(argv[1]);char line[256];
 while(fgets(line,sizeof line,stdin)){int len=strlen(line);while(len&&line[len-1]<63)line[--len]=0;if(!len)continue;
  n=line[0]-63;memset(adj,0,sizeof adj);int bit=0;for(int j=1;j<n;j++)for(int i=0;i<j;i++){int b=((line[1+bit/6]-63)>>(5-bit%6))&1;bit++;if(b){adj[i]|=1<<j;adj[j]|=1<<i;}}
  np=0;for(int j=1;j<n;j++)for(int i=0;i<j;i++){pu[np]=i;pv[np]=j;np++;}
  rec(0,r);}
 fprintf(stderr,"tested=%ld\n",tested);}
