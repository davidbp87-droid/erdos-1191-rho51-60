#!/usr/bin/env python3
"""Verify witness: Golomb ruler, prefix max ratio exactly 4417/2209 for n=51..60."""
from fractions import Fraction
import csv, sys
b=[int(x) for x in open('data/witness.txt').read().strip().split(',')]
def check(b):
    assert len(b)==61 and b[0]==0 and all(b[i]<b[i+1] for i in range(60)), "shape"
    diffs=[b[j]-b[i] for i in range(61) for j in range(i+1,61)]
    assert len(set(diffs))==len(diffs)==1830, "not Golomb"
    return {n:max(Fraction(b[k],k*k) for k in range(1,n+1)) for n in range(51,61)}
m=check(b)
assert all(v==Fraction(4417,2209) for v in m.values()), m
rows=list(csv.DictReader(open('data/bounds.csv')))
assert len(rows)==10
for r in rows:
    n=int(r['n']); assert int(r['b_n'])==b[n]
    assert Fraction(r['prefix_max_ratio'])==m[n]
# negative controls
bad=b.copy(); bad[60]+=1
try: check(bad); sys.exit("negative control 1 accepted")
except AssertionError: pass
bad=b.copy(); bad[47]-=1
try:
    mm=check(bad); assert all(v<4417/2209 for v in mm.values())
    sys.exit("negative control 2 accepted")
except AssertionError: pass
print("verify.py PASS: Golomb, rho_51..rho_60 <= 4417/2209 =", float(Fraction(4417,2209)))
