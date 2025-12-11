% Read CSV file
data = readtable("ber_results.csv");

% Unique modulation orders (M values)
mods = unique(data.mod_order);

figure; 
hold on;

for i = 1:length(mods)
    M = mods(i);

    % Extract rows for this modulation order
    idx = data.mod_order == M;
    
    snr = data.snr_db(idx);
    ber = data.ber(idx);

    % Plot with semilogy
    semilogy(snr, ber, '-o', 'DisplayName', sprintf('%d-QAM', M));
end

xlabel('SNR (dB)');
ylabel('Bit Error Rate (BER)');
title('BER vs SNR for M-QAM over OFDM (AWGN)');
grid on;
legend('show');
set(gca, 'YScale', 'log');
