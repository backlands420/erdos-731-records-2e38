# Independent exact check of the new records of M(n) (least m not dividing C(2n,n)), using Legendre's formula in Python.
import sys
def vp(n,p):
    v=0;a=2*n;b=n
    while a:
        a//=p;b//=p;v+=a-2*b
    return v
def isprimepower(q):
    for p in range(2,q+1):
        if q%p==0:
            x=q
            while x%p==0:x//=p
            return p if x==1 else 0
def M(n):
    q=2
    while True:
        p=isprimepower(q)
        if p:
            e=0;x=q
            while x>1:x//=p;e+=1
            if vp(n,p)<e: return q
        q+=1
recs=[(7802692898, 1129), (10483789866, 1193), (10507610152, 1459), (92951937390, 1487), (94938575263, 1531), (153812463706, 1619), (180650867157, 1621), (240082129064, 1783)]
ok=True
for n,m in recs:
    r=M(n); print(n,m,r, 'OK' if r==m else 'BAD'); ok&=(r==m)
print('ALL OK' if ok else 'FAIL')
