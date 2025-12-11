#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#include "common.h"
#include "fft.h"
#include "qam.h"
#include "channel.h"
#include "ofdm.h"

int main(void) {
    init_rng();

    int mod_orders[] = {4, 16, 64};
    int n_mods = sizeof(mod_orders) / sizeof(mod_orders[0]);

    double snr_list_db[] = {0, 5, 10, 15, 20, 25, 30};
    int n_snr = sizeof(snr_list_db) / sizeof(snr_list_db[0]);

    int n_data_syms = N_FFT * N_OFDM_SYMS;
    int n_bits_max  = n_data_syms * MAX_BITS_PER_SYM;

    uint8_t   *tx_bits = (uint8_t*)malloc(n_bits_max * sizeof(uint8_t));
    uint8_t   *rx_bits = (uint8_t*)malloc(n_bits_max * sizeof(uint8_t));
    complex_t *tx_syms = (complex_t*)malloc(n_data_syms * sizeof(complex_t));
    complex_t *rx_syms = (complex_t*)malloc(n_data_syms * sizeof(complex_t));

    complex_t freq_sym[N_FFT];
    complex_t time_with_cp[N_FFT + CP_LEN];

    if (!tx_bits || !rx_bits || !tx_syms || !rx_syms) {
        fprintf(stderr, "Memory allocation failed\n");
        return 1;
    }

    FILE *csv = fopen("ber_results.csv", "w");
    if (!csv) {
        fprintf(stderr, "Could not open ber_results.csv for writing\n");
        return 1;
    }
    fprintf(csv, "mod_order,snr_db,ber\n");

    printf("5G-like OFDM Link Simulation (C, multi-modulation)\n");
    printf("N_FFT=%d, CP_LEN=%d, N_OFDM_SYMS=%d, N_FRAMES=%d\n\n",
           N_FFT, CP_LEN, N_OFDM_SYMS, N_FRAMES);

    for (int im = 0; im < n_mods; im++) {
        int M = mod_orders[im];
        int bits_per_sym = (int)round(log2((double)M));
        int n_bits = bits_per_sym * n_data_syms;

        printf("=== Modulation: %d-QAM (bits/sym=%d) ===\n", M, bits_per_sym);

        for (int is = 0; is < n_snr; is++) {
            double snr_db = snr_list_db[is];
            long long total_err = 0;
            long long total_bits = 0;

            for (int fr = 0; fr < N_FRAMES; fr++) {
                /* 1) Random bits */
                generate_bits(tx_bits, n_bits);
                
                /* 2) QAM modulation */
                qam_mod(tx_bits, tx_syms, n_bits, M);

                /* 3) OFDM TX + channel + RX */
                int sym_idx = 0;
                for (int sym = 0; sym < N_OFDM_SYMS; sym++) {
                    for (int k = 0; k < N_FFT; k++) {
                        freq_sym[k] = tx_syms[sym_idx + k];
                    }

                    ofdm_tx_symbol(freq_sym, time_with_cp);
                    add_awgn(time_with_cp, N_FFT + CP_LEN, snr_db);
                    ofdm_rx_symbol(time_with_cp, freq_sym);

                    for (int k = 0; k < N_FFT; k++) {
                        rx_syms[sym_idx + k] = freq_sym[k];
                    }
                    sym_idx += N_FFT;
                }

                /* 4) QAM demodulation */
                qam_demod(rx_syms, rx_bits, n_data_syms, M);

                /* 5) Count bit errors */
                for (int i = 0; i < n_bits; i++) {
                    if (tx_bits[i] != rx_bits[i]) {
                        total_err++;
                    }
                }
                total_bits += n_bits;
            }

            double ber = (double)total_err / (double)total_bits;
            printf("M=%2d, SNR=%4.1f dB, BER=%.6e (errors=%lld, bits=%lld)\n",
                   M, snr_db, ber, total_err, total_bits);
            fprintf(csv, "%d,%.2f,%.10e\n", M, snr_db, ber);
        }
        printf("\n");
    }

    fclose(csv);
    free(tx_bits);
    free(rx_bits);
    free(tx_syms);
    free(rx_syms);

    printf("Results ber_results.csv\n");
    return 0;
}

