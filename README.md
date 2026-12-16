# br-mod97-nodiv-z3

[![License: MIT](https://img.shields.io/badge/License-MIT-blue.svg)](LICENSE)
[![Standard: ISO C17](https://img.shields.io/badge/Standard-ISO%20C17-00599C.svg)]()
[![Formal Verification: Z3 UNSAT](https://img.shields.io/badge/Z3%20SMT-2%2F2%20UNSAT-14532D.svg)]()
<!-- Replace with your Zenodo DOI badge after upload:
[![DOI](https://zenodo.org/badge/DOI/10.5281/zenodo.XXXXXXX.svg)](https://doi.org/10.5281/zenodo.XXXXXXX)
-->

**Reproducible artifact for ZND-11:** *"Division-Free, Branchless Validation of Brazilian Public Identifiers (CNJ mod 97, CPF, CNPJ) in Unsigned 32-Bit Arithmetic"* (R. Morbeck, Merun Labs, Brasília, DF, Brazil).

## Overview

A strictly **32-bit, zero-division, branchless** ISO C17 validator for Brazilian judicial process numbers (`CNJ`, Resolution No. 65/2008 / ISO/IEC 7064 `MOD 97-10`) and taxpayer identifiers (`CPF` / `CNPJ`, `mod 11`), exploiting $10^4 \equiv 9 \pmod{97}$:

- **CNJ 4-digit reduction (`uint32_t`):** $y = 9r + d \in [0, 10{,}863]$, $q = (43{,}241 \cdot y) \gg 22$, $\max(43{,}241 y) = 469{,}726{,}983 < 2^{29}$ (**zero 64-bit math, zero branches, zero `div`**).
- **CPF/CNPJ `mod 11` (`uint32_t`):** $s \in [0, 1{,}000]$, $q = (2{,}979 \cdot s) \gg 15$, $\max < 2^{22}$ (**zero branches, zero `div`**).
- **Dual verification:** exhaustive finite-domain check (`970,000/970,000` CNJ + `1,001/1,001` mod 11) + formal bit-vector SMT proof (`verify_z3.py`, `2/2 UNSAT` in `Z3 5.5.0`).

## Quick Reproduction

### Linux / macOS (GCC or Clang)
```bash
make test
python3 verify_z3.py   # optional: requires `pip install z3-solver`
```

### Windows (MSVC x64 Developer Command Prompt)
```bat
build_msvc.bat
```

## Reference Results (`MSVC 18 x64 /O2`, `100,000` CNJ IDs, `ABBA r = 15`)

| Implementation | Latency (`ns/ID`) | Speedup | `rIQR` | Machine Code | `DIV` / `FP` |
| :--- | :---: | :---: | :---: | :---: | :---: |
| `RuntimeDIV` (1-digit `div`) | `68.39 ns` | `1.00x` | `1.55%` | `122 insns / 386 B` | `20` / `0` |
| `Const % 97` (1-digit unrolled) | `57.70 ns` | `1.19x` | `1.11%` | `261 insns / 861 B` | `0` / `0` |
| **`Branchless 4-dig` (Ours)** | **`10.04 ns`** | **`6.78x` / `5.75x`** | **`1.11%`** | **`25 insns / 100 B`** | **`0` / `0`** |

## Papers & Bitcoin Blockchain Provenance

- **Bilingual Preprints (`CC BY 4.0`):** [English (`EN`)](paper/ZND-11_Division_Free_CNJ_CPF_CNPJ_Z3_EN.pdf) · [Português (`PT-BR`)](paper/ZND-11_Validacao_Sem_Divisao_CNJ_CPF_CNPJ_Z3_PT-BR.pdf)
- **Prior-Art Anchoring (Bitcoin Block `#980410`):** Independent cryptographic timestamps (`.ots` OpenTimestamps proofs + RegistrarObra certificates in 8 languages for the papers and English for the `v1.0.0` source snapshot) are included in [`proof/registrarobra/`](proof/registrarobra/README.md) ([TX `1805b786…`](https://mempool.space/tx/1805b786c795e3be4f6c78ef1cd86e7b90c4c04162be86f6d902458f685c3748)).

## Methodology Note

*AI-Accelerated Research:* Conception, architecture, experimental hypotheses, engineering decisions, and full accountability belong to the human author (R. Morbeck, Merun Labs). AI coding and editorial assistants were used to accelerate drafting, typesetting, and bilingual editing; all benchmarks, exhaustive domain checks, and Z3 SMT proofs (`UNSAT`) were executed deterministically on real hardware and are independently reproducible with `make test`, `build_msvc.bat`, and `python3 verify_z3.py`.

## License

Code is released under the **MIT License** (`LICENSE`). Accompanying bilingual papers (`EN` and `PT-BR`) in `paper/` and on Zenodo are licensed under **CC BY 4.0**.
