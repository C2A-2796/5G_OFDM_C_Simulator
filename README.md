The goal of this project is to implement a simplified 5G NR-style downlink physical layer simulator entirely in C. The simulator models M-QAM modulation, OFDM with cyclic prefix, an AWGN channel, and evaluates the bit error rate (BER) versus signal-to-noise ratio (SNR) for different modulation orders.
A single-input single-output (SISO) downlink link is considered, similar to a gNB-to-UE transmission. The main processing blocks are : 
  a. Random bit generation.
  b. M-QAM mapping (QPSK/16-QAM/64-QAM) with Gray-like labelling.
  c. OFDM modulation using an N_FFT = 256 IFFT and cyclic prefix of length 64.
  d.AWGN channel with noise generated via the Box-Muller method
  e.OFDM demodulation (CP removal + FFT) and QAM demapping.
  
