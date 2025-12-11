//
//  qam.h
//  Created by Sudhir yadav
//
#ifndef QAM_H
#define QAM_H

#include "common.h"

void qam_mod(const uint8_t *bits, complex_t *symbols, int n_bits, int M);
void qam_demod(const complex_t *symbols, uint8_t *bits, int n_syms, int M);

#endif /* QAM_H */
