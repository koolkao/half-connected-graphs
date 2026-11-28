/* pairs.c: for each graph6 on stdin print, for every pair s<t: adj(s,t), m, D(s,t) (count of spanning subgraphs
   with exactly two components, s and t separated), and N_conn. d = D/2^m. */
#include <stdio.h>
#include <string.h>
typedef __int128 i128;
int n,m,adj[32]; static i128 Nc[1<<20]; static int E[1<<20];
static void pr(i128 x){char b[64];int k=0;if(x==0){putchar('0');return;}while(x){b[k++]='0'+(int)(x%10);x/=10;}while(k)putchar(b[--k]);}
int main(){char line[256];while(fgets(line,sizeof line,stdin)){int len=strlen(line);while(len&&line[len-1]<63)line[--len]=0;if(!len)continue;
 n=line[0]-63;memset(adj,0,sizeof adj);m=0;int bit=0;for(int j=1;j<n;j++)for(int i=0;i<j;i++){int b=((line[1+bit/6]-63)>>(5-bit%6))&1;bit++;if(b){adj[i]|=1<<j;adj[j]|=1<<i;m++;}}
 int F=1<<n;E[0]=0;for(int S=1;S<F;S++){int v=__builtin_ctz(S);E[S]=E[S&~(1<<v)]+__builtin_popcount(adj[v]&S&~(1<<v));}
 for(int S=1;S<F;S++){int v=__builtin_ctz(S);int R=S&~(1<<v);if(!R){Nc[S]=1;continue;}i128 tot=(i128)1<<E[S];
  for(int sub=(R-1)&R;;sub=(sub-1)&R){int T=sub|(1<<v);tot-=Nc[T]*((i128)1<<E[S&~T]);if(!sub)break;}Nc[S]=tot;}
 for(int s=0;s<n;s++)for(int t=s+1;t<n;t++){i128 D=0;int rest=(F-1)&~(1<<s)&~(1<<t);
  for(int sub=rest;;sub=(sub-1)&rest){int S=sub|(1<<s);D+=Nc[S]*Nc[(F-1)&~S];if(!sub)break;}
  printf("%s %d %d %d %d ",line,s,t,(adj[s]>>t)&1,m);pr(D);putchar(' ');pr(Nc[F-1]);putchar('\n');}}}
