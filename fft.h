#ifndef FFT_H
#define FFT_H

#include "common.h"

void fft(complex_t *x, int N, int inverse);
void ifft(complex_t *x, int N);

#endif /* FFT_H */

