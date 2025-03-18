function [f, fft_magnitude] = fft_oneside(signal, f_s)
% This function calculates the one-sided FFT of a sim signal with sampling
% frequency f_s in [Hz] assuming steady-state after half of sim time.

    N      = length(signal); % Number of samples
    signal = signal(N/2:N);  % FFT window set at steady-state
    N      = length(signal); % Redefine number of samples

    fft_result    = fft(signal);          % Perform FFT
    fft_abs       = abs(fft_result);      % Extract absolute values
    fft_magnitude = [fft_abs(1) / N; 2*fft_abs(2:N/2) / N]; % Scale with #samples
    f             = f_s/N * (0:(N/2-1))'; % Scale with #samples
end