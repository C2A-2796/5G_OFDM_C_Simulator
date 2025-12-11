
//  channel.c
//  
//  Created by Sudhir yadav 


#include <stdlib.h>
#include <math.h>
#include <time.h>
#include "channel.h"

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

static double randu(void) {
    return (rand() + 1.0) / (RAND_MAX + 2.0);
}

void init_rng(void) {
    srand((unsigned int)time(NULL));
}

double randn(void) {
    /* Box–Muller transform */
    double u1 = randu();
    double u2 = randu();
    return sqrt(-2.0 * log(u1)) * cos(2.0 * M_PI * u2);
}

void generate_bits(uint8_t *bits, int n_bits) {
    for (int i = 0; i < n_bits; i++) {
        bits[i] = (uint8_t)(rand() & 0x1);
    }
}

void add_awgn(complex_t *signal, int n_samples, double snr_db) {
    double snr_lin = pow(10.0, snr_db / 10.0);
    /* Assume signal power ~ 1; noise variance per dimension = 1/(2*SNR) */
    double sigma = sqrt(1.0 / (2.0 * snr_lin));

    for (int i = 0; i < n_samples; i++) {
        signal[i].re += sigma * randn();
        signal[i].im += sigma * randn();
    }
}
