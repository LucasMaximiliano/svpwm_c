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
xlim([0 0.5]);
ylim([-50 400]);
title('Motor speed with SVPWM');
legend('Reference', 'Actual', 'Location', 'southeast');
grid on;
subplot(2,1,2);
plot(full_sim_time, stpwm_speed_reference);
hold on;
plot(full_sim_time, stpwm_speed_signal);
xlabel('Time (s)');
ylabel('Mechanical speed (rad/s)');
xlim([0 0.5]);
ylim([-50 400]);
title('Motor speed with STPWM');
legend('Reference', 'Actual', 'Location', 'southeast');
grid on;

% timestamp = datetime('now', 'Format', 'yyyy-MM-dd_HH-mm-ss');
% filename  = sprintf('./plots/speed_plots_%s.png', char(timestamp));
% exportgraphics(speed_plots, filename, 'Resolution', 300);

%%% dq-Current signal (modulated)
dq_current_plots = figure('Name', 'dq-Current analysis', 'NumberTitle', 'off');
subplot(2,1,1);
plot(full_sim_time, svpwm_d_current_signal);
hold on;
plot(full_sim_time, svpwm_q_current_signal);
hold on;
plot(full_sim_time, svpwm_q_current_reference, 'LineWidth', 1.75);
xlabel('Time (s)');
ylabel('dq-Current (A)');
xlim([0 0.5]);
title('dq-Current with SVPWM');
legend('d Current', 'q Current', 'q Current (reference)', 'Location', 'southeast');
grid on;
subplot(2,1,2);
plot(full_sim_time, stpwm_d_current_signal);
hold on;
plot(full_sim_time, stpwm_q_current_signal);
hold on;
plot(full_sim_time, stpwm_q_current_reference, 'LineWidth', 1.75);
xlabel('Time (s)');
ylabel('dq-Current (A)');
xlim([0 0.5]);
title('dq-Current with STPWM');
legend('d Current', 'q Current', 'q Current (reference)', 'Location', 'southeast');
grid on;

% timestamp = datetime('now', 'Format', 'yyyy-MM-dd_HH-mm-ss');
% filename  = sprintf('./plots/dq_current_plots_%s.png', char(timestamp));
% exportgraphics(dq_current_plots, filename, 'Resolution', 300);

% %%% dq-Current signal (ideal)
% pt1_current_loop_approx = figure('Name', 'PT1 current loop approximation', 'NumberTitle', 'off');
% plot(full_sim_time, ideal_d_current_signal);
% hold on;
% plot(full_sim_time, ideal_q_current_signal);
% hold on;
% plot(full_sim_time, ideal_q_current_reference, 'LineWidth', 1.75);
% xlabel('Time (s)');
% ylabel('dq-Current (A)');
% xlim([0.09 0.2]);
% title('Current loop step response');
% legend('d Current', 'q Current', 'q Current (reference)', 'Location', 'southeast');
% grid on;
% 
% timestamp = datetime('now', 'Format', 'yyyy-MM-dd_HH-mm-ss');
% filename  = sprintf('./plots/pt1_current_loop_approx_%s.png', char(timestamp));
% exportgraphics(pt1_current_loop_approx, filename, 'Resolution', 300);

%%  Phase voltage spectrum
%%% Plot the spectrum
voltage_spectrum = figure('Name', 'Phase voltage spectral analysis', 'NumberTitle', 'off');
stem(f,svpwm_voltage_fft_magnitude);
hold on
stem(f,stpwm_voltage_fft_magnitude);
hold off
axis padded;
xlim([0 3000]);
xlabel('Frequency (Hz)');
ylabel('Amplitude of phase a (V)');
title('Phase voltage spectral analysis');
legend('SVPWM', 'STPWM');

% timestamp = datetime('now', 'Format', 'yyyy-MM-dd_HH-mm-ss');
% filename  = sprintf('./plots/voltage_spectrum_%s.png', char(timestamp));
% exportgraphics(voltage_spectrum, filename, 'Resolution', 300);

%%  Phase current spectrum
%%% Plot the spectrum
current_spectrum = figure('Name', 'Phase current spectral analysis', 'NumberTitle', 'off');
stem(f,svpwm_current_fft_magnitude);
hold on
stem(f,stpwm_current_fft_magnitude);
hold off
axis padded;
xlim([0 3000]);
xlabel('Frequency (Hz)');
ylabel('Amplitude of phase a (A)');
title('Phase current spectral analysis');
legend('SVPWM', 'STPWM');

% timestamp = datetime('now', 'Format', 'yyyy-MM-dd_HH-mm-ss');
% filename  = sprintf('./plots/current_spectrum_%s.png', char(timestamp));
% exportgraphics(current_spectrum, filename, 'Resolution', 300);

%%  Duty-cycle
duty_cycle_svpwm = figure('Name', 'Modulation signal with SVPWM', 'NumberTitle', 'off');
plot(full_sim_time,DT_a_svpwm_signal);
hold on
plot(full_sim_time,DT_b_svpwm_signal);
plot(full_sim_time,DT_c_svpwm_signal);
hold off
xlim([0.5 0.52]);
ylim([-315 315]);
xlabel('Time (s)');
ylabel('Amplitude (V)');
title('Modulation signal with SVPWM');
legend('Phase a', 'Phase b', 'Phase c');

duty_cycle_stpwm = figure('Name', 'Modulation signal with STPWM', 'NumberTitle', 'off');
plot(full_sim_time,DT_a_stpwm_signal);
hold on
plot(full_sim_time,DT_b_stpwm_signal);
plot(full_sim_time,DT_c_stpwm_signal);
hold off
xlim([0.5 0.52]);
ylim([-315 315]);
xlabel('Time (s)');
ylabel('Amplitude (V)');
title('Modulation signal with STPWM');
legend('Phase a', 'Phase b', 'Phase c');

timestamp = datetime('now', 'Format', 'yyyy-MM-dd_HH-mm-ss');
filename  = sprintf('./plots/duty_cycle_svpwm_%s.png', char(timestamp));
exportgraphics(duty_cycle_svpwm, filename, 'Resolution', 300);
filename  = sprintf('./plots/duty_cycle_stpwm_%s.png', char(timestamp));
exportgraphics(duty_cycle_stpwm, filename, 'Resolution', 300);