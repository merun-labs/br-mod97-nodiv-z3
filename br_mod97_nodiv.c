/* br_mod97_nodiv.c — Division-Free, Branchless CNJ (mod 97) & CPF/CNPJ (mod 11) in uint32_t
 * Companion artifact to ZND-11:
 *   "Division-Free, Branchless Validation of Brazilian Public Identifiers (CNJ mod 97, CPF, CNPJ)
 *    in Unsigned 32-Bit Arithmetic"
 * Author: R. Morbeck (Merun Labs, Brasilia, DF, Brazil) — MIT License
 *
 * Portable across Windows (MSVC x64 /O2) and POSIX (GCC/Clang -O2).
 */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#ifdef _WIN32
  #define WIN32_LEAN_AND_MEAN
  #include <windows.h>
#else
  #include <time.h>
#endif

#ifdef _MSC_VER
  #define NOINLINE __declspec(noinline)
#else
  #define NOINLINE __attribute__((noinline))
#endif

#define N_IDS 100000
#define ROUNDS 15

static char g_cnj[N_IDS][21];
static volatile uint64_t g_sink = 0;

NOINLINE static uint32_t cnj_mod_runtime_div(const char *s, uint32_t mod) {
    uint32_t r = 0;
    for (int i = 0; i < 20; ++i)
        r = (r * 10u + (uint32_t)(s[i] - '0')) % mod;
    return r;
}

NOINLINE static uint32_t cnj_mod97_const_1dig(const char *s) {
    uint32_t r = 0;
    for (int i = 0; i < 20; ++i)
        r = (r * 10u + (uint32_t)(s[i] - '0')) % 97u;
    return r;
}

/* Pure 32-bit, zero-division, branchless 4-digit chunking (10^4 === 9 mod 97):
 * y = 9*r + d <= 10863; q = (y * 43241u) >> 22 === floor(y / 97); max prod < 2^29.
 */
NOINLINE static uint32_t cnj_mod97_branchless_4dig(const char *s) {
    uint32_t r = 0;
    for (int i = 0; i < 20; i += 4) {
        uint32_t d = (uint32_t)(s[i]   - '0') * 1000u
                   + (uint32_t)(s[i+1] - '0') * 100u
                   + (uint32_t)(s[i+2] - '0') * 10u
                   + (uint32_t)(s[i+3] - '0');
        uint32_t y = r * 9u + d;
        uint32_t q = (y * 43241u) >> 22;
        r = y - q * 97u;
    }
    return r;
}

/* Pure 32-bit, zero-division, branchless mod 11 for CPF/CNPJ weighted sums s in [0, 1000] */
static inline uint32_t mod11_branchless_u32(uint32_t s) {
    uint32_t q = (s * 2979u) >> 15;
    return s - q * 11u;
}

static int verify_exhaustive(void) {
    uint64_t checked = 0;
    uint32_t max_y = 0, max_prod = 0;
    for (uint32_t r = 0; r <= 96u; ++r) {
        for (uint32_t d = 0; d <= 9999u; ++d) {
            uint32_t expected = (r * 10000u + d) % 97u;
            uint32_t y = r * 9u + d;
            uint32_t prod = y * 43241u;
            if (y > max_y) max_y = y;
            if (prod > max_prod) max_prod = prod;
            uint32_t got = y - (prod >> 22) * 97u;
            if (got != expected || got >= 97u) {
                fprintf(stderr, "CNJ FAIL at r=%u d=%u\n", r, d);
                return 1;
            }
            ++checked;
        }
    }
    printf("CNJ 4-DIG EXHAUSTIVE PROOF: %llu / 970000 EXACT PASS (max_y=%u, max_prod=%u < 2^29, 0 branches)\n",
           (unsigned long long)checked, max_y, max_prod);

    uint32_t ok11 = 0;
    for (uint32_t s = 0; s <= 1000u; ++s) {
        uint32_t got = mod11_branchless_u32(s);
        if (got != s % 11u || got >= 11u) {
            fprintf(stderr, "MOD11 FAIL at s=%u\n", s);
            return 1;
        }
        ++ok11;
    }
    printf("CPF/CNPJ MOD-11 EXHAUSTIVE PROOF: %u / 1001 EXACT PASS (max_prod=%u < 2^22, 0 branches)\n",
           ok11, 1000u * 2979u);
    return 0;
}

static double now_us(void) {
#ifdef _WIN32
    static double inv_freq_us = 0.0;
    if (inv_freq_us == 0.0) {
        LARGE_INTEGER f;
        QueryPerformanceFrequency(&f);
        inv_freq_us = 1e6 / (double)f.QuadPart;
    }
    LARGE_INTEGER t;
    QueryPerformanceCounter(&t);
    return (double)t.QuadPart * inv_freq_us;
#else
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (double)ts.tv_sec * 1e6 + (double)ts.tv_nsec * 1e-3;
#endif
}

static double bench_batch(int mode) {
    uint64_t sum = 0;
    volatile uint32_t mod = 97u;
    double t0 = now_us();
    if (mode == 0) {
        for (int i = 0; i < N_IDS; ++i) sum += cnj_mod_runtime_div(g_cnj[i], mod);
    } else if (mode == 1) {
        for (int i = 0; i < N_IDS; ++i) sum += cnj_mod97_const_1dig(g_cnj[i]);
    } else {
        for (int i = 0; i < N_IDS; ++i) sum += cnj_mod97_branchless_4dig(g_cnj[i]);
    }
    double t1 = now_us();
    g_sink ^= sum;
    return t1 - t0;
}

static int cmp_d(const void *a, const void *b) {
    double x = *(const double*)a, y = *(const double*)b;
    return (x > y) - (x < y);
}

int main(void) {
    if (verify_exhaustive() != 0) return 1;

    uint32_t rng = 0xCAFEBABEu;
    for (int i = 0; i < N_IDS; ++i) {
        for (int j = 0; j < 20; ++j) {
            rng = rng * 1664525u + 1013904223u;
            g_cnj[i][j] = (char)('0' + ((rng >> 24) % 10u));
        }
        g_cnj[i][20] = '\0';
    }
    for (int i = 0; i < N_IDS; ++i) {
        uint32_t r0 = cnj_mod_runtime_div(g_cnj[i], 97u);
        uint32_t r1 = cnj_mod97_const_1dig(g_cnj[i]);
        uint32_t r2 = cnj_mod97_branchless_4dig(g_cnj[i]);
        if (r0 != r1 || r0 != r2) { fprintf(stderr, "PARITY FAIL\n"); return 1; }
    }
    printf("PARITY OK: %d/100000 20-digit CNJ IDs match bit-for-bit.\n", N_IDS);

    for (int w = 0; w < 4; ++w) { bench_batch(0); bench_batch(1); bench_batch(2); }

    const char *names[2] = {"RuntimeDIV_1dig vs Branchless4dig", "ConstMod97_1dig vs Branchless4dig"};
    for (int base = 0; base < 2; ++base) {
        double ta[2*ROUNDS], tb[2*ROUNDS], spd[ROUNDS];
        for (int r = 0; r < ROUNDS; ++r) {
            ta[2*r]   = bench_batch(base);
            tb[2*r]   = bench_batch(2);
            tb[2*r+1] = bench_batch(2);
            ta[2*r+1] = bench_batch(base);
            spd[r] = (ta[2*r] + ta[2*r+1]) / (tb[2*r] + tb[2*r+1]);
        }
        qsort(ta, 2*ROUNDS, sizeof(double), cmp_d);
        qsort(tb, 2*ROUNDS, sizeof(double), cmp_d);
        qsort(spd, ROUNDS, sizeof(double), cmp_d);
        double ma = 0.5 * (ta[ROUNDS-1] + ta[ROUNDS]);
        double mb = 0.5 * (tb[ROUNDS-1] + tb[ROUNDS]);
        double ms = spd[ROUNDS/2];
        double riqr = (spd[(3*ROUNDS)/4] - spd[ROUNDS/4]) / ms * 100.0;
        printf("%-35s | base=%7.1f us | nodiv4=%6.1f us | speedup=%5.2fx | rIQR=%4.2f%% | ns/id=%.2f\n",
               names[base], ma, mb, ms, riqr, (mb * 1000.0) / N_IDS);
    }
    return 0;
}
