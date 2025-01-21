%%  Torque harmonics
%%% Extract torque signal from Simulink model
signal_element = out.M_M.getElement(1);
torque_signal  = signal_element.Values.Data;

%%% Perform FFT
f_s = 1/dt;                          % Sampling frequency [Hz]
N   = length(torque_signal);         % Number of samples

fft_result    = fft(torque_signal);
fft_oneside   = fft_result(1:N/2);
fft_magnitude = abs(fft_oneside) / (N/2);

%%% Plot the harmonics
f                     = f_s * (0:N/2-1) / N;
f_fund                = f_N;
harmonic_order        = f / f_fund;
amplitude_fund        = fft_magnitude(2);
fft_magnitude_percent = (fft_magnitude / amplitude_fund) * 100;

torque_harmonics = figure('Name', 'Torque harmonics analysis', 'NumberTitle', 'off');
bar(harmonic_order, fft_magnitude_percent);
xlim([0, 60]);
xlabel('Harmonic order');
ylabel('Amplitude (% of fundamental)');
title('STPWM torque harmonics');

%%% Save the plot
timestamp = datetime('now', 'Format', 'yyyy-MM-dd_HH-mm-ss');
filename  = sprintf('./plots/stpwm_torque_harmonics_%s.png', char(timestamp)); % Convert datetime to char
exportgraphics(torque_harmonics, filename, 'Resolution', 300);