#!/usr/bin/env python3
"""Second implementation: Sidon pair sums distinct + integer cap inequalities."""
b=[int(x) for x in open('data/witness.txt').read().strip().split(',')]
sums=[b[i]+b[j] for i in range(61) for j in range(i,61)]
assert len(set(sums))==len(sums)==1891, "pair sums not distinct (not Sidon/Golomb)"
# 4417/2209 cap as exact integer inequalities, tight at k=47
for k in range(1,61):
    assert 2209*b[k] <= 4417*k*k, k
assert 2209*b[47]==4417*47*47
# lowered bound 4416/2209 must fail
assert any(2209*b[k] > 4416*k*k for k in range(1,61))
print("verify2.py PASS: Sidon pair sums distinct, cap tight at k=47, lowered bound rejected")
