

#include "ofdm.h"
#include "fft.h"

void ofdm_tx_symbol(const complex_t *freq_sym, complex_t *time_with_cp) {
    complex_t tmp[N_FFT];

    for (int i = 0; i < N_FFT; i++) {
        tmp[i] = freq_sym[i];
    }

    /* IFFT to time domain */
    ifft(tmp, N_FFT);

    /* Add CP: last CP_LEN samples prepend */
    for (int i = 0; i < CP_LEN; i++) {
        time_with_cp[i] = tmp[N_FFT - CP_LEN + i];
    }
    for (int i = 0; i < N_FFT; i++) {
        time_with_cp[CP_LEN + i] = tmp[i];
    }
}

void ofdm_rx_symbol(const complex_t *time_with_cp, complex_t *freq_sym) {
    complex_t tmp[N_FFT];

    /* Remove CP */
    for (int i = 0; i < N_FFT; i++) {
        tmp[i] = time_with_cp[CP_LEN + i];
    }

    /* FFT back to frequency domain */
    fft(tmp, N_FFT, 0);

    for (int i = 0; i < N_FFT; i++) {
        freq_sym[i] = tmp[i];
    }
}
