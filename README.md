# Erdős #731 — record values of M(n) (least m not dividing C(2n,n)) from 2^30 to 2^38

Finite computation. It does NOT address the asymptotic question of #731 (still open).
M(n) = least m >= 1 with m not dividing C(2n,n) (OEIS A006197; always a prime power).

Prior work: OEIS A006197 b-file to n=10000; Martini (rolottr/erdos-731-central-binomial-records, 26/12/2026) has the complete record table to n<2^30 (last record M(657017205)=1109) and a census to 2^30; Balsa a census to 10^8.
Not repeated here.

## New result
All n with 2^30 <= n < 2^38 = 274,877,906,944 and M(n) > 1109 (to 2^34) or M(n) > 1459 (2^34 to 2^38) were found, which gives the complete record sequence of M(n) up to n < 2^38.
Eight new record-setters beyond Martini's last record M(657017205)=1109:

| n | M(n) |
|---|---|
| 7,802,692,898 | 1129 |
| 10,483,789,866 | 1193 |
| 10,507,610,152 | 1459 |
| 92,951,937,390 | 1487 |
| 94,938,575,263 | 1531 |
| 153,812,463,706 | 1619 |
| 180,650,867,157 | 1621 |
| 240,082,129,064 | 1783 |

(M is a prime: 1129, 1193, 1459, 1487, 1531, 1619, 1621, 1783: every integer 1..M-1 divides C(2n,n) and M does not.)
data/ has every n found with M(n) above the threshold in each range (1,173 values), with its exact M(n).

## Method
c731.c: m | C(2n,n) for all m <= R iff, for every prime p <= R with p^e <= R < p^(e+1), n+n has at least e carries in base p (Kummer). Tests are ordered by measured failure rate, so most n stop after one or two tests; survivors get exact M(n) by Legendre's formula. 2^30..2^34 took about 2 minutes, 2^34..2^38 about 37 minutes, on 3 cores.
## Verification
see review/NOTES.txt: an independent program (rv731.c, Legendre's formula) gives the identical candidate sets on nine windows of 2*10^8 values around every record (not the full range); the program reproduces all 27 published records above 300 below 2^30; the 8 records are re-checked exactly in Python (review/verify731.py).
Limit: the full range 2^30..2^38 was scanned by c731.c only; rv731.c was not run on all of it.

## Second check before publishing
A second Claude session wrote review/check2_731.py (pure Python, base-p carry counting, written without reading c731.c or rv731.c; run as `python check2_731.py .` from the repository root). Results:
* The 8 records have exactly the stated M(n).
* A random sample of 150 of the 1,173 listed values has 0 mismatches.
* Taking running maxima over the two candidate files gives exactly the 8 records above.
* Rescanning every n in windows of 200,000 around the records at 10,507,610,152, 153,812,463,706 and 240,082,129,064 gives exactly the candidates listed in those windows.
Like rv731.c, it does not cover the full range 2^30..2^38.
