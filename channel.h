//
//  channel.h
//  Created by Sudhir yadav


#ifndef CHANNEL_H
#define CHANNEL_H

#include "common.h"

void init_rng(void);
void generate_bits(uint8_t *bits, int n_bits);
double randn(void);
void add_awgn(complex_t *signal, int n_samples, double snr_db);

#endif /* CHANNEL_H */
