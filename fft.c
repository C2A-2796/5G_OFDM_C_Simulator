
#include <math.h>
#include "fft.h"

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

void fft(complex_t *x, int N, int inverse) {
    int j = 0;

    /* Bit-reversal permutation */
    for (int i = 0; i < N; i++) {
        if (i < j) {
            complex_t tmp = x[i];
            x[i] = x[j];
            x[j] = tmp;
        }
        int m = N >> 1;
        while (m >= 1 && j >= m) {
            j -= m;
            m >>= 1;
        }
        j += m;
    }

    /* Cooley–Tukey */
    // cooley tukey algorithm reduce DFT from O(N^2) to O(Nlog2N) by
    // using divide and conquer approach .
    
    
    
    for (int len = 2; len <= N; len <<= 1) {
        double ang = 2.0 * M_PI / len * (inverse ? 1.0 : -1.0);
        complex_t wlen = {cos(ang), sin(ang)};
        for (int i = 0; i < N; i += len) {
            complex_t w = {1.0, 0.0};
            for (int k = 0; k < len / 2; k++) {
                complex_t u = x[i + k];
                complex_t v = c_mul(x[i + k + len / 2], w);
                x[i + k] = c_add(u, v);
                x[i + k + len / 2] = c_sub(u, v);
                w = c_mul(w, wlen);
            }
        }
    }

    /* Normalize for IFFT */
    if (inverse) {
        for (int i = 0; i < N; i++) {
            x[i].re /= N;
            x[i].im /= N;
        }
    }
}

void ifft(complex_t *x, int N) {
    fft(x, N, 1);
}
