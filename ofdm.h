//
//  ofdm.h
//  Created by Sudhir yadav 
//
#ifndef OFDM_H
#define OFDM_H

#include "common.h"

void ofdm_tx_symbol(const complex_t *freq_sym, complex_t *time_with_cp);
void ofdm_rx_symbol(const complex_t *time_with_cp, complex_t *freq_sym);

#endif /* OFDM_H */
