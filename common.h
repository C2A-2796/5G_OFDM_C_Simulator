#ifndef COMMON_H
#define COMMON_H

#include <stdint.h>

/* ---- System parameters ---- */
#define N_FFT        256
#define CP_LEN       64
#define N_OFDM_SYMS  14
#define N_FRAMES     200

/* Max bits per QAM symbol (for 64QAM) */
#define MAX_BITS_PER_SYM 6

typedef struct {
    double re;
    double im;
} complex_t;

/* ---- Small inline complex helpers ---- */
static inline complex_t c_add(complex_t a, complex_t b) {
    complex_t c = {a.re + b.re, a.im + b.im};
    return c;
}

static inline complex_t c_sub(complex_t a, complex_t b) {
    complex_t c = {a.re - b.re, a.im - b.im};
    return c;
}

static inline complex_t c_mul(complex_t a, complex_t b) {
    complex_t c = {a.re*b.re - a.im*b.im, a.re*b.im + a.im*b.re};
    return c;
}

static inline double c_abs2(complex_t a) {
    return a.re*a.re + a.im*a.im;
}

#endif /* COMMON_H */

