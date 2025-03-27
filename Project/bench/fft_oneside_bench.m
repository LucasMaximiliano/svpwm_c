function [f, fft_magnitude] = fft_oneside_bench(signal, f_s, window_type, N_fft)
% This function calculates the one-sided FFT of a sim signal with
% sampling frequency f_s in [Hz] assuming steady-state. It uses a
% rectangular window and no zero-padding by default.

    N = length(signal); % Original number of samples

    % Default values (no padding, rect window) ---------
    if nargin < 3
        window_type = 'rect';
    end
    if nargin < 4
        N_fft = N;
    end

    % Window selection ---------------------------------
    switch lower(window_type)
        case 'flattop'
            window = flattopwin(N);
        case 'rect'
            window = ones(N, 1);
        otherwise
            error('fft_oneside_bench:InvalidWindow', ...
                'Unsupported window type. Use "rect" or "flattop".');
    end
    window_gain = sum(window) / N;
    signal_windowed = signal .* window;

    % Zero-padding
    signal_padded = [signal_windowed; zeros(N_fft - N, 1)];

    % Perform FFT
    fft_result = fft(signal_padded, N_fft);
    
    % Compute magnitude
    fft_abs = abs(fft_result);
    fft_magnitude = [fft_abs(1) / (N * window_gain);
                     2 * fft_abs(2:N_fft/2) / (N * window_gain)];
                                   
    % Frequency axis
    f = f_s / N_fft * (0:(N_fft/2 - 1))'; 
    
end