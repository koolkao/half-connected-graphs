/* match.c ctxfile: stream graph6 networks on stdin; for each terminal pair with 2C > W compute the reduced ratio
   (2C-W)/(W-2D) and report it if it equals some context ratio c1/(1-c1) from ctxfile (lines "a/b ..."). */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
typedef __int128 i128;
int n,m,adj[32]; static i128 Nc[1<<16]; static int E[1<<16];
static i128 gcd(i128 a,i128 b){if(a<0)a=-a;if(b<0)b=-b;while(b){i128 t=a%b;a=b;b=t;}return a;}
static i128 parse(const char*s,const char**end){i128 x=0;while(*s>='0'&&*s<='9'){x=x*10+(*s-'0');s++;}*end=s;return x;}
typedef struct{i128 a,b;}fr; static fr ctx[100000]; static int nc=0;
static int cmpf(const void*x,const void*y){const fr*p=x,*q=y;if(p->a!=q->a)return p->a<q->a?-1:1;if(p->b!=q->b)return p->b<q->b?-1:1;return 0;}
int main(int argc,char**argv){FILE*f=fopen(argv[1],"r");char line[512];
 while(fgets(line,sizeof line,f)){const char*e;i128 a=parse(line,&e);if(*e!='/')continue;i128 b=parse(e+1,&e);ctx[nc].a=a;ctx[nc].b=b;nc++;}
 qsort(ctx,nc,sizeof(fr),cmpf);
 while(fgets(line,sizeof line,stdin)){int len=strlen(line);while(len&&line[len-1]<63)line[--len]=0;if(!len)continue;
  n=line[0]-63;memset(adj,0,sizeof adj);m=0;int bit=0;for(int j=1;j<n;j++)for(int i=0;i<j;i++){int b=((line[1+bit/6]-63)>>(5-bit%6))&1;bit++;if(b){adj[i]|=1<<j;adj[j]|=1<<i;m++;}}
  int F=1<<n;E[0]=0;for(int S=1;S<F;S++){int v=__builtin_ctz(S);E[S]=E[S&~(1<<v)]+__builtin_popcount(adj[v]&S&~(1<<v));}
  for(int S=1;S<F;S++){int v=__builtin_ctz(S);int R=S&~(1<<v);if(!R){Nc[S]=1;continue;}i128 tot=(i128)1<<E[S];
   for(int sub=(R-1)&R;;sub=(sub-1)&R){int T=sub|(1<<v);tot-=Nc[T]*((i128)1<<E[S&~T]);if(!sub)break;}Nc[S]=tot;}
  i128 W=(i128)1<<m,C=Nc[F-1]; if(2*C<=W)continue;
  for(int s=0;s<n;s++)for(int t=s+1;t<n;t++){i128 D=0;int rest=(F-1)&~(1<<s)&~(1<<t);
   for(int sub=rest;;sub=(sub-1)&rest){int S=sub|(1<<s);D+=Nc[S]*Nc[(F-1)&~S];if(!sub)break;}
   i128 a=2*C-W,b=W-2*D,g=gcd(a,b);fr key={a/g,b/g};
   if(bsearch(&key,ctx,nc,sizeof(fr),cmpf)){char buf[80];int k=0;i128 x=key.a;do{buf[k++]='0'+(int)(x%10);x/=10;}while(x);
     printf("%s %d %d ",line,s,t);while(k)putchar(buf[--k]);putchar('/');x=key.b;k=0;do{buf[k++]='0'+(int)(x%10);x/=10;}while(x);while(k)putchar(buf[--k]);putchar('\n');fflush(stdout);}}}}
