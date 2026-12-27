# Own check for #731: M(n) via Kummer carry counts (count carries of n+n in base p),
# prime powers taken in increasing order. Checks the 8 records, the candidate files'
# values on a sample, record consistency, and rescans windows around records.
import sys, random, os
def primes(N):
    s=bytearray([1])*(N+1); s[0]=s[1]=0
    for i in range(2,int(N**.5)+1):
        if s[i]: s[i*i::i]=bytearray(len(s[i*i::i]))
    return [i for i in range(N+1) if s[i]]
P=primes(4000)
PP=sorted((p**e,p,e) for p in P for e in range(1,13) if p**e<=4000)
def carries(n,p):
    c=0;k=0
    while n or c:
        d=n%p; s=2*d+c
        c = 1 if s>=p else 0; k+=c; n//=p
    return k
def M(n):
    for q,p,e in PP:
        if carries(n,p)<e: return q
    return None
def first_fail_above(n,R):
    # returns M(n) if M(n)>R else None (fast reject)
    for q,p,e in PP:
        if q>R: return M(n)
        if carries(n,p)<e: return None
d=sys.argv[1]
recs=[(7802692898,1129),(10483789866,1193),(10507610152,1459),(92951937390,1487),(94938575263,1531),(153812463706,1619),(180650867157,1621),(240082129064,1783)]
bad=0
for n,m in recs:
    r=M(n)
    if r!=m: bad+=1; print('REC BAD',n,m,r)
print('records ok' if not bad else 'records bad')
c1=[tuple(map(int,l.split())) for l in open(os.path.join(d,'data/candidates_2e30_2e34_Mgt1109.txt'))]
c2=[tuple(map(int,l.split())) for l in open(os.path.join(d,'data/candidates_2e34_2e38_Mgt1459.txt'))]
allc=c1+c2
random.seed(1); samp=random.sample(allc,150)
sb=sum(1 for n,m in samp if M(n)!=m); print('sample of 150 candidate values, mismatches',sb)
# record consistency from candidates
best=1109; got=[]
for n,m in sorted(allc):
    if m>best: best=m; got.append((n,m))
print('records from candidate lists match' if got==recs else ('MISMATCH',got))
print('count',len(allc))
# windows rescan
W=int(sys.argv[2]) if len(sys.argv)>2 else 200000
for n0,R,cl in [(240082129064,1459,c2),(10507610152,1109,c1),(153812463706,1459,c2)]:
    lo=n0-W//2; hi=n0+W//2
    found=sorted((n,first_fail_above(n,R)) for n in range(lo,hi) if first_fail_above(n,R))
    ref=sorted((n,m) for n,m in cl if lo<=n<hi)
    print('window',n0,W,'found',len(found),'match' if found==ref else 'DIFF')
