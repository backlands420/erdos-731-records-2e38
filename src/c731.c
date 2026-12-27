// Erdos 731: find all n in [lo,hi) with M(n) > R  (M(n)=least m not dividing C(2n,n)), Kummer carries.
// usage: c731 lo hi R threads
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <omp.h>
typedef unsigned __int128 u128; typedef uint64_t u64;
typedef struct { u64 p, m; int e; double pass; } T;
static int ntests; static T tests[400];
static inline u64 qd(u64 n, u64 m){ return (u64)(((u128)n*m)>>64); }
// number of carries of n+n in base p (capped at need)
static inline int carries_ge(u64 n, const T*t){
  int c=0, need=t->e; unsigned carry=0; u64 p=t->p, m=t->m; u64 half=(p+1)/2; // digit d, carry-in c: carry out iff 2d+c>=p
  while(n){ u64 q=qd(n,m); u64 d=n-q*p; n=q; unsigned co = (2*d+carry>=p); c+=co; carry=co; if(c>=need) return 1; if(!n) break; }
  return c>=need;
}
static int isprime(u64 x){ if(x<2) return 0; for(u64 i=2;i*i<=x;i++) if(x%i==0) return 0; return 1; }
static u64 magic(u64 p){ return (u64)(((u128)1<<64)/p)+1; }
// exact M(n) by plain Legendre (independent from carry code)
static u64 Mexact(u64 n){
  for(u64 q=2;;q++){
    // q prime power?
    u64 p=0; for(u64 d=2;d*d<=q;d++) if(q%d==0){p=d;break;} if(!p) p=q;
    u64 x=q; int e=0; while(x%p==0){x/=p;e++;} if(x!=1) continue;
    // v_p(C(2n,n)) by Legendre
    int v=0; u64 pp=p; while(pp<=2*n){ v+= (2*n/pp) - 2*(n/pp); if(pp>(~0ULL)/p) break; pp*=p; }
    if(v<e) return q;
  }
}
int main(int argc,char**argv){
  u64 lo=strtoull(argv[1],0,10), hi=strtoull(argv[2],0,10), R=strtoull(argv[3],0,10); int th=atoi(argv[4]);
  omp_set_num_threads(th);
  // tests: for each prime p<=R, e=floor(log_p R)
  ntests=0;
  for(u64 p=2;p<=R;p++) if(isprime(p)){ int e=0; u64 x=1; while(x*p<=R){x*=p;e++;} tests[ntests].p=p; tests[ntests].e=e; tests[ntests].m=magic(p); ntests++; }
  // estimate pass rates by sampling
  u64 S=200000; u64 seed=88172645463325252ULL;
  for(int i=0;i<ntests;i++) tests[i].pass=0;
  for(u64 s=0;s<S;s++){ seed^=seed<<13; seed^=seed>>7; seed^=seed<<17; u64 n=lo+ (seed%(hi-lo)); for(int i=0;i<ntests;i++) tests[i].pass+=carries_ge(n,&tests[i]); }
  // order: ascending pass rate (cost ~ similar)
  for(int i=0;i<ntests;i++) for(int j=i+1;j<ntests;j++) if(tests[j].pass<tests[i].pass){T t=tests[i];tests[i]=tests[j];tests[j]=t;}
  fprintf(stderr,"tests %d first pass rates: %.3f %.3f %.3f (p=%lu e=%d)\n",ntests,tests[0].pass/S,tests[1].pass/S,tests[2].pass/S,tests[0].p,tests[0].e);
  // popcount test for p=2 handled in generic; fine
  u64 CH=1ULL<<24; u64 nch=(hi-lo+CH-1)/CH; u64 found=0;
  #pragma omp parallel for schedule(dynamic,1)
  for(u64 c=0;c<nch;c++){
    u64 a=lo+c*CH, b=a+CH; if(b>hi) b=hi;
    for(u64 n=a;n<b;n++){
      int ok=1;
      for(int i=0;i<ntests;i++) if(!carries_ge(n,&tests[i])){ok=0;break;}
      if(ok){ u64 M=Mexact(n);
        #pragma omp critical
        { printf("%lu %lu\n",n,M); fflush(stdout); found++; } }
    }
    if(c%64==0){ fprintf(stderr,"chunk %lu/%lu\n",c,nch); }
  }
  fprintf(stderr,"done found=%lu\n",found);
  return 0;
}
