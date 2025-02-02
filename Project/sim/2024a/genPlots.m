%%% Extract signals from Simulink model with prePlots.m
load("simData.mat");

%%  Current harmonics
%%% Plot the spectrum
f = f/10^3; % Convert to [kHz]
current_harmonics = figure('Name', 'Current harmonics analysis', 'NumberTitle', 'off');
stem(f,svpwm_current_fft_magnitude);
hold on
stem(f,stpwm_current_fft_magnitude);
axis padded;
xlim([-1, 100]);
yscale('log');
xlabel('Frequency (kHz)');
ylabel('Amplitude (A)');
title('Current harmonics');
legend('SVPWM', 'STPWM');


%%% Save the plot
timestamp = datetime('now', 'Format', 'yyyy-MM-dd_HH-mm-ss');
filename  = sprintf('./plots/current_harmonics_%s.png', char(timestamp));
exportgraphics(current_harmonics, filename, 'Resolution', 300);