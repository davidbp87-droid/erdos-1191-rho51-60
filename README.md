# Erdős #1191 ($1000) — quadratic Golomb profile: upper bounds for ρ₅₁…ρ₆₀

**Outcome: finite PARTIAL result only.** For Golomb rulers
0=b₀<b₁<…<bₙ (all pairwise differences distinct) let
ρₙ = min max_{1≤k≤n} b_k/k². The explicit witness in
`data/witness.txt` (61 marks, b₆₀=7007) gives

  ρₙ ≤ 4417/2209 ≈ 1.999547   for every n = 51,…,60

(`data/bounds.csv`; the maximum prefix ratio 4417/2209 is attained
at k=47, b₄₇=4417, and prefixes of the witness serve each n≤60).
By monotonicity and the exact value ρ₃₄=1201/900 (Stolzberg, EPAD
z2kwn4, VERIFIED 2026-12-28), every ρₙ above also satisfies
ρₙ ≥ 1201/900 ≈ 1.334444. Exact values for n≥35 are **not**
determined; neither asymptotic question of Erdős #1191 is resolved
and this is **not a prize claim**, although #1191 carries Erdős's
$1000 prize. The bound is a heuristic-search witness and may well
not be best possible; failed searches below it exclude nothing.

Witness: 0,1,4,11,24,32,46,72,109,128,166,183,241,253,282,336,341,427,443,476,579,639,836,901,926,1040,1102,1181,1220,1341,1588,1641,1808,2041,2191,2297,2324,2599,2675,2961,2991,3267,3470,3534,3847,3948,4032,4417,4461,4467,4973,5191,5378,5534,5603,5924,6021,6266,6409,6700,7007

Author: David Balsa <davidbp87@gmail.com>. Consent: yes, David
authorised the work, publication and submission. Produced with AI
assistance: Muse (Meta), model Muse Spark 1.3, with adversarial
self-review. David has not personally checked the mathematics.
No peer review.

## Prior work and novelty (checked 2026-12-29, before computing and again before publishing)
- Exact ρ values: EPAD working report ρ₁…ρ₂₁; DerFredy httr89/esybn7
  ρ₂₂…ρ₂₉; Juan Beltran hsaqfx ρ₃₀…ρ₃₂; Stolzberg z2kwn4 (28 Dec
  2026, VERIFIED) exact ρ₃₃=1112/841, ρ₃₄=1201/900 and upper bounds
  ρ₃₅…ρ₃₇. No ρ₅₁…ρ₆₀ value or bound was located in EPAD #1191
  submissions (Dec-2026 items found are the k²·log₂(2k) envelope
  profile, a different quantity, and asymptotic/Lean work).
- Author's own #1191 work: envelope Λ_n(1)=1/ln2 for n≤721,
  ρ₃₀≤13/10, ρ₃₁…ρ₄₀ and ρ₄₁…ρ₅₀ upper bounds (repo
  davidbp87-droid/erdos-1191-rho41-50, EPAD a6wljc VERIFIED
  2026-12-28: ρ₄₈–ρ₅₀≤630/361≈1.745). This package extends the
  quadratic profile beyond n=50; it does not repeat those indices,
  and its bound (≈2.0) is weaker per index than the n≤50 bounds.
- OEIS A003022 (optimal Golomb lengths; internal page read
  2026-12-29, terms to 28 marks, Links read: no ρ profile; the
  sequence has no b-file beyond the displayed terms). A005282
  (greedy Sidon) is a different ruler. Zenodo/DataCite Dec-2026
  #1191 items located are asymptotic (Voskresenskii, Zenodo
  25465346/25465347) or Lean kernels (25703725, Stolzberg);
  teorth/erdosproblems issue search located no ρ₅₁+ table; GitHub
  repo search located no ρ₅₁…ρ₆₀ bound. Dated negative search, not
  a priority proof.

## Method and honest limits
Randomized DFS with restarts (`search.c`, nice -n 10; caps
⌊Vk²⌋ with V=2, candidate order x+U[0,200), seed 1: found on
restart 0 after 2818 nodes; parameters and failed attempts at
V≤1.95 and N≥65 in `logs/search.log`). Heuristic failures below
4417/2209 are **not exclusions**; no lower bound beyond 1201/900
is claimed. Checkpoint: `search.c` appends each found witness to
its output file immediately.

## Verification (adversarial, second implementation, negative controls)
- `verify.py` (stdlib, exact Fractions): witness is Golomb (1830
  distinct differences), prefix max ratio exactly 4417/2209 for
  n=51…60, `bounds.csv` consistent; negative controls (perturbed
  marks) rejected.
- `verify2.py` (second implementation): Sidon pair sums distinct
  (1891 sums), integer cap inequalities 2209·b_k≤4417·k² tight at
  k=47, lowered bound 4416/2209 rejected.
- Clean-copy `./run.sh` PASS: both verifiers plus recompiled
  `search.c` reproducing the witness byte-identically.
  SHA256SUMS included.

Repository: https://github.com/davidbp87-droid/erdos-1191-rho51-60
