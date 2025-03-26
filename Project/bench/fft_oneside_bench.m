function [f, fft_magnitude] = fft_oneside_bench(signal, f_s)
% This function calculates the one-sided FFT of a sim signal with
% sampling frequency f_s in [Hz] assuming steady-state. It uses a
% rectangular window per default.
    N           = length(signal); % Number of samples
    fft_result  = fft(signal);    % Perform FFT
    window_gain = 1;

    % Window selection (optional) ---------------------------------
    window          = flattopwin(N);
    window_gain     = sum(window) / N;
    signal_windowed = signal .* window;
    fft_result      = fft(signal_windowed);
    % -------------------------------------------------------------
    
    fft_abs       = abs(fft_result);      % Extract absolute values
    fft_magnitude = [fft_abs(1) / (N*window_gain);
        2*fft_abs(2:N/2) / (N*window_gain)];
                                          % Scale mag with #samples
    f             = f_s/N * (0:(N/2-1))'; % Scale f with #samples
end