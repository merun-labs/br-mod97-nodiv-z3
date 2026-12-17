# Bitcoin Blockchain Provenance (RegistrarObra)

This directory contains independent prior-art proofs anchored in the **Bitcoin mainnet** via [RegistrarObra](https://registrarobra.com.br) (OpenTimestamps / Merkle root anchoring) for **`br-mod97-nodiv-z3` (`ZND-11`)**.

## Bitcoin Mainnet Anchor Summary

| Field | Value |
| :--- | :--- |
| **Bitcoin Block** | `#980410` |
| **Block Timestamp** | `2026-12-16 12:44:03 UTC` (`16/12/2026 09:44:03 BRT`) |
| **Block Hash** | `00000000000000000001672edf01909c189208998fb4ec8cf4775ebdd2a46cfc` |
| **Bitcoin Transaction (TXID)** | [`1805b786c795e3be4f6c78ef1cd86e7b90c4c04162be86f6d902458f685c3748`](https://mempool.space/tx/1805b786c795e3be4f6c78ef1cd86e7b90c4c04162be86f6d902458f685c3748) |
| **Declared Author / Holder** | `R. Morbeck` (`Merun Labs Ltda · CNPJ 42.879.955/0001-00`) |

## Anchored Artifacts

| Artifact | SHA-256 | Certificates | OpenTimestamps Proof |
| :--- | :--- | :--- | :--- |
| [`paper/ZND-11_Division_Free_CNJ_CPF_CNPJ_Z3_EN.pdf`](../../paper/ZND-11_Division_Free_CNJ_CPF_CNPJ_Z3_EN.pdf) | `fe1b22cb508a06a181c1380710f44315686cd43a8b70c11103900d5ec5c85033` | [`paper-en/`](paper-en/) (8 languages: `pt-BR`, `en`, `es`, `fr`, `it`, `de`, `zh-CN`, `ja`) | [`ots/prova-blockchain-arquivo-DA3B7734.ots`](ots/prova-blockchain-arquivo-DA3B7734.ots) |
| [`paper/ZND-11_Validacao_Sem_Divisao_CNJ_CPF_CNPJ_Z3_PT-BR.pdf`](../../paper/ZND-11_Validacao_Sem_Divisao_CNJ_CPF_CNPJ_Z3_PT-BR.pdf) | `541bfea66799f77954ae475f51793b409684a3d71aa189245c0f11b840c2743d` | [`paper-pt-br/`](paper-pt-br/) (8 languages: `pt-BR`, `en`, `es`, `fr`, `it`, `de`, `zh-CN`, `ja`) | [`ots/prova-blockchain-arquivo-7476CC30.ots`](ots/prova-blockchain-arquivo-7476CC30.ots) |
| `br-mod97-nodiv-z3-v1.0.0-src.zip` *(clean source archive of commit `ae70919e87d81f6d4d5cdb423144bc09a4651e4d`)* | `b04cb6188dc2057046825c1f12ebf891fc244b3e8750176f2c62a2e55e884ce2` | [`source-v1.0.0/`](source-v1.0.0/) (`en`) | [`ots/prova-blockchain-arquivo-93B7ABC2.ots`](ots/prova-blockchain-arquivo-93B7ABC2.ots) |

## Independent Verification (Zero Third-Party Trust Required)

### 1. Verify Paper SHA-256 Hashes
```bash
sha256sum paper/ZND-11_Division_Free_CNJ_CPF_CNPJ_Z3_EN.pdf \
          paper/ZND-11_Validacao_Sem_Divisao_CNJ_CPF_CNPJ_Z3_PT-BR.pdf
```

### 2. Verify Independently via OpenTimestamps (`ots`)
```bash
# Requires opentimestamps-client (`pip install opentimestamps-client`)
ots verify proof/registrarobra/ots/prova-blockchain-arquivo-DA3B7734.ots \
           -f /tmp/v10_anchored.pdf  # extract v1.0 via: git show d0c8ac9:paper/ZND-11_Division_Free_CNJ_CPF_CNPJ_Z3_EN.pdf

ots verify proof/registrarobra/ots/prova-blockchain-arquivo-7476CC30.ots \
           -f /tmp/v10_anchored.pdf  # extract v1.0 via: git show d0c8ac9:paper/ZND-11_Validacao_Sem_Divisao_CNJ_CPF_CNPJ_Z3_PT-BR.pdf
```

### 3. Verify Online
- **Bitcoin Explorer:** https://mempool.space/tx/1805b786c795e3be4f6c78ef1cd86e7b90c4c04162be86f6d902458f685c3748
- **RegistrarObra Public Portal:**
  - Paper EN: https://registrarobra.com.br/verificar?hash=fe1b22cb508a06a181c1380710f44315686cd43a8b70c11103900d5ec5c85033
  - Paper PT-BR: https://registrarobra.com.br/verificar?hash=541bfea66799f77954ae475f51793b409684a3d71aa189245c0f11b840c2743d
  - Source `v1.0.0`: https://registrarobra.com.br/verificar?hash=b04cb6188dc2057046825c1f12ebf891fc244b3e8750176f2c62a2e55e884ce2

> **Version Provenance Note (`v1.0` Anchor vs. `v1.2` PDFs):** The SHA-256 digests and OpenTimestamps (`.ots`) proofs in this directory anchor the **initial `v1.0` release** prior to subsequent `v1.1`/`v1.2` academic revisions. To verify the `.ots` proofs against the exact anchored `v1.0` bytes, extract the `v1.0` file via `git show d0c8ac9:paper/<file>.pdf > /tmp/v10.pdf` (when present in repository history) or use the original `v1.0` Zenodo archival zip rather than passing the revised `v1.2` PDF in `paper/`.
