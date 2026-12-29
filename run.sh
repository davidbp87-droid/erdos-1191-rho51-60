#!/bin/sh
set -eu
cd "$(dirname "$0")"
python3 verify.py
python3 verify2.py
cc -O2 -o /tmp/search1191 search.c
rm -f /tmp/witness1191.txt
nice -n 10 /tmp/search1191 2 1 60 1 2000000 20 200 /tmp/witness1191.txt > /tmp/search1191.log
diff data/witness.txt /tmp/witness1191.txt
echo "run.sh PASS (search reproduces witness byte-identically)"
