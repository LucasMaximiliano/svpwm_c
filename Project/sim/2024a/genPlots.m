%%  Current harmonics
%%% Extract current signal from Simulink model
current_signal = out.i_abc.Data(:, 1);

%%% Perform FFT
f_s            = 1/dt;                   % Sampling frequency [Hz]
N              = length(current_signal); % Number of samples
current_signal = current_signal(N/2:N);  % FFT window set at steady-state
N              = length(current_signal); % Redefine number of samples

fft_result    = fft(current_signal);     % Perform FFT
fft_abs       = abs(fft_result);         % Extract absolute values
fft_magnitude = [fft_abs(1) / N; 2*fft_abs(2:N/2) / N];

%%% Plot the harmonics
f                      = f_s/N * (0:(N/2-1))';
%f_fund                = f_N;
%harmonic_order        = f / f_fund;
%amplitude_fund        = fft_magnitude(2);
%fft_magnitude_percent = (fft_magnitude / amplitude_fund) * 100;

current_harmonics = figure('Name', 'Current harmonics analysis', 'NumberTitle', 'off');
%stem(harmonic_order, fft_magnitude_percent);
stem(f,fft_magnitude);
%xlim([0, 60]);
%xlabel('Harmonic order');
%ylabel('Amplitude (% of fundamental)');
title('STPWM current harmonics');

%%% Save the plot
timestamp = datetime('now', 'Format', 'yyyy-MM-dd_HH-mm-ss');
filename  = sprintf('./plots/stpwm_current_harmonics_%s.png', char(timestamp));
exportgraphics(current_harmonics, filename, 'Resolution', 300);