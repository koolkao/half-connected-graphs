/* brute.c: independent check. For each graph6 line, enumerate all 2^m edge subsets in Gray-code order? no:
   plain loop; connectivity by union-find. Prints g6 n m N 2^(m-1) and HALF/no. */
#include <stdio.h>
#include <string.h>
int main(){char line[512];while(fgets(line,sizeof line,stdin)){int len=strlen(line);while(len&&line[len-1]<63)line[--len]=0;if(!len)continue;
 int n=line[0]-63,m=0,eu[64],ev[64],bit=0;for(int j=1;j<n;j++)for(int i=0;i<j;i++){int b=((line[1+bit/6]-63)>>(5-bit%6))&1;bit++;if(b){eu[m]=i;ev[m]=j;m++;}}
 unsigned long long cnt=0,W=1ULL<<m;
 for(unsigned long long F=0;F<W;F++){int p[32];for(int i=0;i<n;i++)p[i]=i;int c=n;
  for(int i=0;i<m&&c>1;i++)if(F>>i&1){int x=eu[i],y=ev[i];while(p[x]!=x)x=p[x];while(p[y]!=y)y=p[y];if(x!=y){p[x]=y;c--;}}
  cnt+=(c==1);}
 printf("%s %d %d %llu %llu %s\n",line,n,m,cnt,W/2,cnt==W/2?"HALF":"no");fflush(stdout);}}
