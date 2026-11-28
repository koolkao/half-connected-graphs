/* types.c: for each graph6 (connected) on stdin, for each terminal pair s<t print the network type
   counts: M (edges), C = #connected spanning subgraphs, D = #spanning subgraphs with exactly two components
   separating s and t. Mode "net": print only pairs with 2C > 2^M as reduced ratio (2C-W)/(W-2D).
   Mode "ctx": for each edge e=uv print reduced C1/(W1-C1), C1 = N_conn(G-e), W1 = 2^{m-1}. */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
typedef __int128 i128;
int n,m,adj[32],eu[64],ev[64];
static i128 Nc[1<<16]; static int E[1<<16];
static void pr(i128 x){char b[64];int k=0;if(x==0){putchar('0');return;}if(x<0){putchar('-');x=-x;}while(x){b[k++]='0'+(int)(x%10);x/=10;}while(k)putchar(b[--k]);}
static i128 gcd(i128 a,i128 b){if(a<0)a=-a;if(b<0)b=-b;while(b){i128 t=a%b;a=b;b=t;}return a;}
static void ncall(void){int F=1<<n;E[0]=0;for(int S=1;S<F;S++){int v=__builtin_ctz(S);E[S]=E[S&~(1<<v)]+__builtin_popcount(adj[v]&S&~(1<<v));}
 for(int S=1;S<F;S++){int v=__builtin_ctz(S);int R=S&~(1<<v);if(!R){Nc[S]=1;continue;}i128 tot=(i128)1<<E[S];
  for(int sub=(R-1)&R;;sub=(sub-1)&R){int T=sub|(1<<v);tot-=Nc[T]*((i128)1<<E[S&~T]);if(!sub)break;}Nc[S]=tot;}}
static void parse(char*line){n=line[0]-63;memset(adj,0,sizeof adj);m=0;int bit=0;for(int j=1;j<n;j++)for(int i=0;i<j;i++){int b=((line[1+bit/6]-63)>>(5-bit%6))&1;bit++;if(b){adj[i]|=1<<j;adj[j]|=1<<i;eu[m]=i;ev[m]=j;m++;}}}
int main(int argc,char**argv){int ctx=argc>1&&!strcmp(argv[1],"ctx");char line[256];
 while(fgets(line,sizeof line,stdin)){int len=strlen(line);while(len&&line[len-1]<63)line[--len]=0;if(!len)continue;parse(line);
  if(!ctx){ncall();int F=(1<<n)-1;i128 W=(i128)1<<m,C=Nc[F];if(2*C<=W)continue;
   for(int s=0;s<n;s++)for(int t=s+1;t<n;t++){i128 D=0;int rest=F&~(1<<s)&~(1<<t);
     for(int sub=rest;;sub=(sub-1)&rest){int S=sub|(1<<s);D+=Nc[S]*Nc[F&~S];if(!sub)break;}
     i128 a=2*C-W,b=W-2*D,g=gcd(a,b);pr(a/g);putchar('/');pr(b/g);printf(" %s %d %d %d ",line,s,t,m);pr(C);putchar(' ');pr(D);putchar('\n');}}
  else{int m0=m;int au[64],av[64];memcpy(au,eu,sizeof au);memcpy(av,ev,sizeof av);
   for(int h=0;h<m0;h++){memset(adj,0,sizeof adj);for(int i=0;i<m0;i++)if(i!=h){adj[au[i]]|=1<<av[i];adj[av[i]]|=1<<au[i];}
     ncall();i128 C1=Nc[(1<<n)-1],W1=(i128)1<<(m0-1),a=C1,b=W1-C1,g=gcd(a,b);pr(a/g);putchar('/');pr(b/g);printf(" %s %d %d %d\n",line,au[h],av[h],m0);}}}}
