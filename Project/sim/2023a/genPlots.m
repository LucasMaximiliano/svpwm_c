close all;

%%% Extract signals from Simulink model with prePlots.m
load("simData.mat");

%%  Phase voltage waveform
%%% Plot the waveforms
t = t*10^3; % Convert to [ms]
voltage_waveforms = figure('Name', 'Phase voltage waveform analysis', 'NumberTitle', 'off');
subplot(2,1,1);
plot(t,svpwm_voltage_snapped);
xlabel('Time (ms)');
ylabel('Amplitude of phase a (V)');
title('Phase voltage with SVPWM');
subplot(2,1,2);
plot(t,stpwm_voltage_snapped);
xlabel('Time (ms)');
ylabel('Amplitude of phase a (V)');
title('Phase voltage with STPWM');

%%% Save the plot
timestamp = datetime('now', 'Format', 'yyyy-MM-dd_HH-mm-ss');
filename  = sprintf('./plots/voltage_waveforms_%s.png', char(timestamp));
exportgraphics(voltage_waveforms, filename, 'Resolution', 300);


%%  Phase voltage spectrum
%%% Plot the spectrum
f = f/10^3; % Convert to [kHz]
voltage_spectrum = figure('Name', 'Phase voltage spectral analysis', 'NumberTitle', 'off');
stem(f,svpwm_voltage_fft_magnitude);
hold on
stem(f,stpwm_voltage_fft_magnitude);
hold off
axis padded;
xlim([-1, 100]);
%yscale('log');
xlabel('Frequency (kHz)');
ylabel('Amplitude of phase a (V)');
title('Phase voltage spectral analysis');
legend('SVPWM', 'STPWM');

%%% Save the plot
timestamp = datetime('now', 'Format', 'yyyy-MM-dd_HH-mm-ss');
filename  = sprintf('./plots/voltage_spectrum_%s.png', char(timestamp));
exportgraphics(voltage_spectrum, filename, 'Resolution', 300);