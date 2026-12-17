"""verify_z3.py — Formal Bit-Vector SMT/Z3 Verification for ZND-11
Companion artifact to ZND-11:
  "Division-Free, Branchless Validation of Brazilian Public Identifiers (CNJ mod 97, CPF, CNPJ)
   in Unsigned 32-Bit Arithmetic"
Author: R. Morbeck (Merun Labs, Brasilia, DF, Brazil) — MIT License

Requires: pip install z3-solver
"""
import time
from z3 import BitVec, BitVecVal, Solver, UGE, ULE, URem, LShR, ZeroExt, Or, unsat

def prove_cnj_mod97():
    t0 = time.perf_counter()
    s = Solver()
    r = BitVec('r', 32)
    d = BitVec('d', 32)
    s.add(ULE(r, 96))
    s.add(ULE(d, 9999))

    r64, d64 = ZeroExt(32, r), ZeroExt(32, d)
    ref = URem(r64 * 10000 + d64, 97)

    y = r * 9 + d
    prod64 = ZeroExt(32, y) * 43241
    q = LShR(y * 43241, 22)
    rem = y - q * 97

    s.add(Or(
        UGE(prod64, BitVecVal(1 << 32, 64)),
        UGE(rem, 97),
        ZeroExt(32, rem) != ref,
    ))
    res = s.check()
    dt = (time.perf_counter() - t0) * 1000.0
    print(f"[Z3-1] CNJ 4-digit mod 97 (M=43241, s=22): {res} ({dt:.1f} ms)")
    assert res == unsat

def prove_mod11():
    t0 = time.perf_counter()
    s = Solver()
    v = BitVec('s', 32)
    # Covers numeric CPF/CNPJ (max s=585) AND Alphanumeric CNPJ IN RFB 2.229/2024 (max s=2,622)
    # up to the exact theoretical upper bound s <= 32,767
    s.add(ULE(v, 32767))

    prod64 = ZeroExt(32, v) * 2979
    q = LShR(v * 2979, 15)
    rem = v - q * 11

    s.add(Or(
        UGE(prod64, BitVecVal(1 << 32, 64)),
        UGE(rem, 11),
        rem != URem(v, 11),
    ))
    res = s.check()
    dt = (time.perf_counter() - t0) * 1000.0
    print(f"[Z3-2] CPF/CNPJ (num+alnum) mod 11 (M=2979, s=15, v<=32767): {res} ({dt:.1f} ms)")
    assert res == unsat

if __name__ == '__main__':
    prove_cnj_mod97()
    prove_mod11()
    print("ALL Z3 SMT PROOFS: 2/2 UNSAT (FORMALLY PROVEN)")
