# br-mod97-nodiv-z3

[![License: MIT](https://img.shields.io/badge/License-MIT-blue.svg)](LICENSE)
[![Standard: ISO C17](https://img.shields.io/badge/Standard-ISO%20C17-00599C.svg)]()
[![DOI](https://zenodo.org/badge/DOI/10.5281/zenodo.25294691.svg)](https://doi.org/10.5281/zenodo.25294691)

**Reproducible artifact for ZND-11 (`v1.2.0`):** *"Division-Free, Branchless Validation of Brazilian Public Identifiers (CNJ mod 97, CPF, Numeric & Alphanumeric CNPJ) in Unsigned 32-Bit Arithmetic"* (R. Morbeck, Merun Labs, Brasília, DF, Brazil · [ORCID 0009-0009-8291-4263](https://orcid.org/0009-0009-8291-4263)).

## Overview (`v1.2.0` — Dual-Silicon Bare-Metal + Formal Z3 + ISA Gate)

Strictly 32-bit, division-free, branchless ISO C17 reductions for:
- **CNJ Resolution 65 (20-digit ISO/IEC 7064 `MOD 97-10`):** 4-digit folding ($10^4 \equiv 9 \pmod{97}$) with $q = (43{,}241 \cdot y) \gg 22$ (`max_prod = 469,726,983 < 2^29`, `970,000/970,000` exhaustive pass + `Z3 BitVec 32 UNSAT`);
- **CPF / Numeric & Alphanumeric CNPJ (`mod 11`, IN RFB No. 2.229/2024):** $q = (2{,}979 \cdot s) \gg 15$ proven exact up to $s \le 32{,}767$ (`32,768/32,768` exhaustive pass + `Z3 BitVec 32 UNSAT`, covering Alphanumeric CNPJ max $s = 2{,}622$ and official RFB vector `12.ABC.345/01DE-35`).

`v1.2.0` includes end-to-end `cnj_validate_nodiv` (`40 insns`), `cpf_validate_nodiv` (`77 insns`), and `cnpj_validate_nodiv` (`121 insns`, all `0 FP/DIV`), Core-2 pinning, `95%` bootstrap CIs (`B = 4,000`), exact $2^{15}$ Wilcoxon tests, and archived Linux bare-metal verification ([`results/linux_arrow_lake_v12.txt`](results/linux_arrow_lake_v12.txt): `7.19x–7.34x`, `5.34–5.54 ns/ID`, `rIQR <= 1.60%`).

## Quick Reproduction

```bash
# Linux / macOS (GCC or Clang)
make test
make prove   # optional Z3 SMT bit-vector proof (pip install z3-solver)
```
```bat
:: Windows (MSVC x64 Developer Command Prompt)
build_msvc.bat
```

## Dual-Silicon Bare-Metal Results (`100,000` CNJ IDs, `r = 15` ABBA)

| Host / Compiler | Pair (`Branchless 4-dig` vs. Base) | Latency | Speedup [95% Boot CI] | `rIQR` | Wilcoxon $p$ | Code Size / ISA Gate |
| :--- | :--- | :---: | :---: | :---: | :---: | :---: |
| **AMD Zen 2 / MSVC 19.50** | vs. `Runtime DIV (1-dig)` | `10.99 ns/ID` | **`6.75x`** `[6.68, 6.83]` | `2.23%` | `6.10e-05` | `25 ins / 100 B · PASS` |
| **Intel Arrow Lake / GCC 15.2** | vs. `Runtime DIV (1-dig)` | **`5.31 ns/ID`** | **`7.14x`** `[7.11, 7.19]` | `1.51%` | `6.10e-05` | `29 ins / 96 B · PASS` |
| **Intel Arrow Lake / GCC 15.2** | vs. `Const % 97 (1-dig)` | **`5.31 ns/ID`** | **`7.24x`** `[7.18, 7.28]` | `1.36%` | `6.10e-05` | **`188.3 M IDs/s` (`0` DIV/FP/EVEX)** |

## Papers & Bitcoin Blockchain Provenance

- **Bilingual Preprints (`v1.2`, `CC BY 4.0`):** [English (`EN`)](paper/ZND-11_Division_Free_CNJ_CPF_CNPJ_Z3_EN.pdf) · [Português (`PT-BR`)](paper/ZND-11_Validacao_Sem_Divisao_CNJ_CPF_CNPJ_Z3_PT-BR.pdf)
- **Prior-Art Anchoring (Bitcoin Block `#980410`):** Independent `.ots` OpenTimestamps proofs and RegistrarObra certificates archived in [`proof/registrarobra/`](proof/registrarobra/README.md) ([TX `1805b786…`](https://mempool.space/tx/1805b786c795e3be4f6c78ef1cd86e7b90c4c04162be86f6d902458f685c3748)).

## Methodology Note

*AI-Accelerated Research:* Conception, architecture, experimental hypotheses, engineering decisions, and full accountability belong to the human author (R. Morbeck, Merun Labs). AI coding and editorial assistants were used to accelerate drafting, typesetting, and bilingual editing; all proofs, benchmarks, and disassembly audits were executed deterministically on real bare-metal hardware and are independently reproducible with `make test` or `build_msvc.bat`.

## License

Code is released under the **MIT License** (`LICENSE`). Accompanying bilingual papers (`EN` and `PT-BR`) in `paper/` and on Zenodo are licensed under **CC BY 4.0**.
