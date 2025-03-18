close all;

%%% Extract signals from Simulink model with prePlots.m first!
load("simData.mat");

%%  Scope data
%%% Speed signal
speed_plots = figure('Name', 'Mechanical speed analysis', 'NumberTitle', 'off');
subplot(2,1,1);
plot(full_sim_time, svpwm_speed_reference);
hold on;
plot(full_sim_time, svpwm_speed_signal);
xlabel('Time (s)');
ylabel('Mechanical speed (rad/s)');
title('Motor speed with SVPWM');
legend('Reference', 'Actual');
grid on;
subplot(2,1,2);
plot(full_sim_time, stpwm_speed_reference);
hold on;
plot(full_sim_time, stpwm_speed_signal);
xlabel('Time (s)');
ylabel('Mechanical speed (rad/s)');
title('Motor speed with STPWM');
legend('Reference', 'Actual');
grid on;

timestamp = datetime('now', 'Format', 'yyyy-MM-dd_HH-mm-ss');
filename  = sprintf('./plots/speed_plots_%s.png', char(timestamp));
exportgraphics(speed_plots, filename, 'Resolution', 300);

%%% dq-Current signal
dq_current_plots = figure('Name', 'dq-Current analysis', 'NumberTitle', 'off');
subplot(2,1,1);
plot(full_sim_time, svpwm_d_current_signal);
hold on;
plot(full_sim_time, svpwm_q_current_signal);
hold on;
plot(full_sim_time, svpwm_q_current_reference, 'LineWidth', 1.75);
xlabel('Time (s)');
ylabel('dq-Current (A)');
title('dq-Current with SVPWM');
legend('d Current', 'q Current', 'q Current (reference)');
grid on;
subplot(2,1,2);
plot(full_sim_time, stpwm_d_current_signal);
hold on;
plot(full_sim_time, stpwm_q_current_signal);
hold on;
plot(full_sim_time, stpwm_q_current_reference, 'LineWidth', 1.75);
xlabel('Time (s)');
ylabel('dq-Current (A)');
title('dq-Current with STPWM');
legend('d Current', 'q Current', 'q Current (reference)');
grid on;

timestamp = datetime('now', 'Format', 'yyyy-MM-dd_HH-mm-ss');
filename  = sprintf('./plots/dq_current_plots_%s.png', char(timestamp));
exportgraphics(dq_current_plots, filename, 'Resolution', 300);

%%  Phase voltage waveform
%%% Plot the waveforms
%t = t*10^3; % Convert to [ms]
%voltage_waveforms = figure('Name', 'Phase voltage waveform analysis', 'NumberTitle', 'off');
%subplot(2,1,1);
%plot(t,svpwm_voltage_snapped);
%xlabel('Time (ms)');
%ylabel('Amplitude of phase a (V)');
%title('Phase voltage with SVPWM');
%subplot(2,1,2);
%plot(t,stpwm_voltage_snapped);
%xlabel('Time (ms)');
%ylabel('Amplitude of phase a (V)');
%title('Phase voltage with STPWM');

%%% Save the plot
%timestamp = datetime('now', 'Format', 'yyyy-MM-dd_HH-mm-ss');
%filename  = sprintf('./plots/voltage_waveforms_%s.png', char(timestamp));
%exportgraphics(voltage_waveforms, filename, 'Resolution', 300);


%%  Phase voltage spectrum
%%% Plot the spectrum
voltage_spectrum = figure('Name', 'Phase voltage spectral analysis', 'NumberTitle', 'off');
stem(f,svpwm_voltage_fft_magnitude);
hold on
stem(f,stpwm_voltage_fft_magnitude);
hold off
axis padded;
xlim([0, 5000]);
xlabel('Frequency (Hz)');
ylabel('Amplitude of phase a (V)');
title('Phase voltage spectral analysis');
legend('SVPWM', 'STPWM');

%%% Save the plot
timestamp = datetime('now', 'Format', 'yyyy-MM-dd_HH-mm-ss');
filename  = sprintf('./plots/voltage_spectrum_%s.png', char(timestamp));
exportgraphics(voltage_spectrum, filename, 'Resolution', 300);

%%  Phase current spectrum
%%% Plot the spectrum
current_spectrum = figure('Name', 'Phase current spectral analysis', 'NumberTitle', 'off');
stem(f,svpwm_current_fft_magnitude);
hold on
stem(f,stpwm_current_fft_magnitude);
hold off
axis padded;
xlim([0, 5000]);
xlabel('Frequency (Hz)');
ylabel('Amplitude of phase a (A)');
title('Phase current spectral analysis');
legend('SVPWM', 'STPWM');

%%% Save the plot
timestamp = datetime('now', 'Format', 'yyyy-MM-dd_HH-mm-ss');
filename  = sprintf('./plots/current_spectrum_%s.png', char(timestamp));
exportgraphics(current_spectrum, filename, 'Resolution', 300);