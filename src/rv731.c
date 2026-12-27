// independent reviewer: Legendre formula, plain order, window scan. usage rv731 lo hi R
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
typedef uint64_t u64;
static int pr[400], pe[400], np;
static inline int vp(u64 n,u64 p){ int v=0; u64 a=2*n,b=n; while(a){ a/=p; b/=p; v+=(int)(a-2*b); } return v; }
int main(int c,char**v){ u64 lo=strtoull(v[1],0,10),hi=strtoull(v[2],0,10),R=strtoull(v[3],0,10);
  for(int p=2;p<=(int)R;p++){ int ok=1; for(int d=2;d*d<=p;d++) if(p%d==0){ok=0;break;} if(!ok) continue; int e=0; u64 x=1; while(x*p<=R){x*=p;e++;} pr[np]=p; pe[np]=e; np++; }
  for(u64 n=lo;n<hi;n++){ int ok=1; for(int i=np-1;i>=0;i--) if(vp(n,pr[i])<pe[i]){ok=0;break;} if(ok) printf("%lu\n",n); }
  return 0; }
