//
//  qam.c
//  Created by Sudhir yadav

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "qam.h"

static int bits_to_int(const uint8_t *bits, int m)
{
    int x = 0;
    for (int i = 0; i < m; i++) {
        x = (x << 1) | (bits[i] & 0x1);
        //x = (x * 2 ) | ( bits[i] & 0 *1 );
        
    }
    return x;
}

static void int_to_bits(int val, uint8_t *bits, int m)
{
    for (int i = m - 1; i >= 0; i--) {
        bits[i] = (uint8_t)(val & 0x1);
        val >>= 1;
    }
}


static void build_qam_constellation(int M, complex_t *constel) {
    int m_side = (int)round(sqrt((double)M));  // 2,4,8 for 4,16,64
    if (m_side * m_side != M) {
        fprintf(stderr, "Error: M must be a perfect square (4,16,64).\n");
        exit(1);
    }

    int idx = 0;
    for (int row = 0; row < m_side; row++) {
        for (int col = 0; col < m_side; col++) {
            double re = 2*col - (m_side - 1);  // ... -3,-1,1,3 ...
            double im = 2*row - (m_side - 1);
            constel[idx].re = re;
            constel[idx].im = im;
            idx++;
        }
    }
 
    // Normalize average energy to 1
    double avgE = 0.0;
    for (int i = 0; i < M; i++) {
        avgE += c_abs2(constel[i]);
         // avgE += re^2 + im^2 ;
        //avgE = (constel[i].re) ^2 + (constel[i].im) ^2 ;
    }
    avgE /= M;
    double scale = 1.0 / sqrt(avgE);
    for (int i = 0; i < M; i++) {
        constel[i].re *= scale;
        constel[i].im *= scale;
    }
}

void qam_mod(const uint8_t *bits, complex_t *symbols, int n_bits, int M) {
    int bits_per_sym = (int)round(log2((double)M));
    int n_syms = n_bits / bits_per_sym;

    complex_t *constel = (complex_t*)malloc(sizeof(complex_t)*M);
    build_qam_constellation(M, constel);

    for (int i = 0; i < n_syms; i++) {
        int idx = bits_to_int(&bits[i*bits_per_sym], bits_per_sym);
        symbols[i] = constel[idx];
    }

    free(constel);
}

void qam_demod(const complex_t *symbols, uint8_t *bits, int n_syms, int M) {
    int bits_per_sym = (int)round(log2((double)M));
    complex_t *constel = (complex_t*)malloc(sizeof(complex_t)*M);
    build_qam_constellation(M, constel);

    for (int i = 0; i < n_syms; i++) {
        int best_idx = 0;
        double best_dist = 1e30;
        for (int k = 0; k < M; k++) {
            double dre = symbols[i].re - constel[k].re;
            double dim = symbols[i].im - constel[k].im;
            double dist = dre*dre + dim*dim;
            if (dist < best_dist) {
                best_dist = dist;
                best_idx = k;
            }
        }
        int_to_bits(best_idx, &bits[i*bits_per_sym], bits_per_sym);
    }

    free(constel);
}
