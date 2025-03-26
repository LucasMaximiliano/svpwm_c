% This script processes & plots the experimental data exported from
% the test-bench.

close all;

%   SVPWM =========================================================
%%  Oscilloscope
%%% Extract high resolution data from .csv files
current_channel = readmatrix("data/phase-c-current_svpwm_high_res.csv");
pwm_channel     = readmatrix("data/phase-c-pwm_svpwm_high_res.csv");
%%% Get rid of title and other NaN entries
time_osci_high_res    = current_channel(3:end, 1);
current_meas_high_res = current_channel(3:end, 2);
pwm_meas_high_res     = pwm_channel(3:end, 2);
%%% Create PWM plot
time_osci_high_res = time_osci_high_res*1e6;
pwm_plot_svpwm = figure('Name', 'Phase current and PWM measurements with SVPWM', ...
    'NumberTitle', 'off');
yyaxis left;
plot(time_osci_high_res, pwm_meas_high_res);
ylabel('Phase c voltage (V)');
ylim([-350 350]);
yyaxis right;
plot(time_osci_high_res, current_meas_high_res);
ylabel('Phase c current (A)');
xlabel('Time (us)');
xlim([-43 100]);
title('PWM period with SVPWM');

timestamp = datetime('now', 'Format', 'yyyy-MM-dd_HH-mm-ss');
filename  = sprintf('./plots/pwm_plot_svpwm_%s.png', char(timestamp));
exportgraphics(pwm_plot_svpwm, filename, 'Resolution', 300);
%%% Extract low resolution data from .csv files
pwm_channel     = readmatrix("data/phase-c-pwm_svpwm_low_res.csv");
%%% Get rid of title and other NaN entries
pwm_meas_low_res     = pwm_channel(3:end, 2);
%%%  Create PWM FFT plot
%%%% Set fft range as a multiple (x1) of T_PWM (100e-6)
[f, pwm_fft_magnitude] = fft_oneside_bench(pwm_meas_low_res, 10e3);
voltage_spectrum_svpwm = figure('Name', 'Phase voltage spectrum with SVPWM', 'NumberTitle', 'off');
stem(f, pwm_fft_magnitude);
xlim([0 3000]);
xlabel('Frequency (Hz)');
ylabel('Amplitude of phase c (V)');
title('Phase voltage spectrum with SVPWM');

timestamp = datetime('now', 'Format', 'yyyy-MM-dd_HH-mm-ss');
filename  = sprintf('./plots/voltage_spectrum_svpwm_%s.png', char(timestamp));
exportgraphics(voltage_spectrum_svpwm, filename, 'Resolution', 300);

%%  UltraZohm
%%% Extract data from .csv file
ultrazohm_data = readmatrix("data/ultrazohm_svpwm.csv");
time_ctrl = ultrazohm_data(:,1);
i_a       = ultrazohm_data(:,2);
i_b       = ultrazohm_data(:,3);
i_c       = ultrazohm_data(:,4);
omega_r   = ultrazohm_data(:,6);
DT_a      = ultrazohm_data(:,17);
DT_b      = ultrazohm_data(:,18);
DT_c      = ultrazohm_data(:,19);
%%% Reset time axis
time_ctrl = time_ctrl - time_ctrl(1);
%%% Create speed plot
speed_plot_svpwm = figure('Name', 'Motor speed measurements with SVPWM', ...
    'NumberTitle', 'off');
plot(time_ctrl, 60/(2*pi)*omega_r);
hold off;
ylabel('Motor speed (RPM)');
xlabel('Time (s)');
ylim([990 1008]);
xlim([0 10]);
title('Motor speed measurements with SVPWM');

timestamp = datetime('now', 'Format', 'yyyy-MM-dd_HH-mm-ss');
filename  = sprintf('./plots/speed_plot_svpwm_%s.png', char(timestamp));
exportgraphics(speed_plot_svpwm, filename, 'Resolution', 300);
%%% Create phase current plot
time_ctrl = time_ctrl*1e3;
current_plot_svpwm = figure('Name', 'Phase current measurements with SVPWM', ...
    'NumberTitle', 'off');
plot(time_ctrl, i_a);
hold on;
plot(time_ctrl, i_b);
plot(time_ctrl, i_c);
hold off;
ylabel('Phase currents (A)');
xlabel('Time (ms)');
ylim([-2.5 2.5]);
xlim([0 100]);
title('Phase current measurements with SVPWM');
legend('Phase a', 'Phase b', 'Phase c');

timestamp = datetime('now', 'Format', 'yyyy-MM-dd_HH-mm-ss');
filename  = sprintf('./plots/current_plot_svpwm_%s.png', char(timestamp));
exportgraphics(current_plot_svpwm, filename, 'Resolution', 300);
%%% Create phase current FFT plot
[f, i_c_fft_magnitude] = fft_oneside_bench(i_c, 10e3);
current_spectrum_svpwm = figure('Name', 'Phase current spectrum with SVPWM', 'NumberTitle', 'off');
stem(f, i_c_fft_magnitude);
xlim([0 3000]);
xlabel('Frequency (Hz)');
ylabel('Amplitude of phase c (A)');
title('Phase current spectrum with SVPWM');

timestamp = datetime('now', 'Format', 'yyyy-MM-dd_HH-mm-ss');
filename  = sprintf('./plots/current_spectrum_svpwm_%s.png', char(timestamp));
exportgraphics(current_spectrum_svpwm, filename, 'Resolution', 300);
%%% Create duty cycle plot
duty_cycle_plot_svpwm = figure('Name', 'Duty-cycle computation with SVPWM', ...
    'NumberTitle', 'off');
plot(time_ctrl, DT_a);
hold on;
plot(time_ctrl, DT_b);
plot(time_ctrl, DT_c);
hold off;
ylabel('Duty-cycle amplitude');
xlabel('Time (ms)');
ylim([0 1]);
xlim([0 100]);
title('Duty-cycle computation with SVPWM');
legend('Phase a', 'Phase b', 'Phase c');

timestamp = datetime('now', 'Format', 'yyyy-MM-dd_HH-mm-ss');
filename  = sprintf('./plots/duty_cycle_plot_svpwm_%s.png', char(timestamp));
exportgraphics(duty_cycle_plot_svpwm, filename, 'Resolution', 300);

%   STPWM =========================================================
%%  Oscilloscope
%%% Extract data from .csv files
current_channel = readmatrix("data/phase-c-current_stpwm_high_res.csv");
pwm_channel     = readmatrix("data/phase-c-pwm_stpwm_high_res.csv");
%%% Get rid of title and other NaN entries
time_osci_high_res    = current_channel(3:end, 1);
current_meas_high_res = current_channel(3:end, 2);
pwm_meas_high_res     = pwm_channel(3:end, 2);
%%% Create PWM plot
time_osci_high_res = time_osci_high_res*1e6;
pwm_plot_stpwm = figure('Name', 'Phase current and PWM measurements with STPWM', ...
    'NumberTitle', 'off');
yyaxis left;
plot(time_osci_high_res, pwm_meas_high_res);
ylabel('Phase c voltage (V)');
ylim([-350 350]);
yyaxis right;
plot(time_osci_high_res, current_meas_high_res);
ylabel('Phase c current (A)');
xlabel('Time (us)');
xlim([-43 100]);
title('PWM period with STPWM');

timestamp = datetime('now', 'Format', 'yyyy-MM-dd_HH-mm-ss');
filename  = sprintf('./plots/pwm_plot_stpwm_%s.png', char(timestamp));
exportgraphics(pwm_plot_stpwm, filename, 'Resolution', 300);
%%% Extract low resolution data from .csv files
current_channel = readmatrix("data/phase-c-current_stpwm_low_res.csv");
pwm_channel     = readmatrix("data/phase-c-pwm_stpwm_low_res.csv");
%%% Get rid of title and other NaN entries
pwm_meas_low_res     = pwm_channel(3:end, 2);
%%% Create PWM FFT plot
[f, pwm_fft_magnitude] = fft_oneside_bench(pwm_meas_low_res, 10e3);
voltage_spectrum_stpwm = figure('Name', 'Phase voltage spectrum with STPWM', 'NumberTitle', 'off');
stem(f, pwm_fft_magnitude);
xlim([0 3000]);
xlabel('Frequency (Hz)');
ylabel('Amplitude of phase c (V)');
title('Phase voltage spectrum with STPWM');

timestamp = datetime('now', 'Format', 'yyyy-MM-dd_HH-mm-ss');
filename  = sprintf('./plots/voltage_spectrum_stpwm_%s.png', char(timestamp));
exportgraphics(voltage_spectrum_stpwm, filename, 'Resolution', 300);

%%  UltraZohm
%%% Extract data from .csv file
ultrazohm_data = readmatrix("data/ultrazohm_stpwm.csv");
time_ctrl = ultrazohm_data(:,1);
i_a       = ultrazohm_data(:,2);
i_b       = ultrazohm_data(:,3);
i_c       = ultrazohm_data(:,4);
omega_r   = ultrazohm_data(:,6);
DT_a      = ultrazohm_data(:,8);
DT_b      = ultrazohm_data(:,9);
DT_c      = ultrazohm_data(:,10);
%%% Reset time axis
time_ctrl = time_ctrl - time_ctrl(1);
%%% Create speed plot
speed_plot_stpwm = figure('Name', 'Motor speed measurements with STPWM', ...
    'NumberTitle', 'off');
plot(time_ctrl, 60/(2*pi)*omega_r);
hold off;
ylabel('Motor speed (RPM)');
xlabel('Time (s)');
ylim([990 1008]);
xlim([0 10]);
title('Motor speed measurements with STPWM');

timestamp = datetime('now', 'Format', 'yyyy-MM-dd_HH-mm-ss');
filename  = sprintf('./plots/speed_plot_stpwm_%s.png', char(timestamp));
exportgraphics(speed_plot_stpwm, filename, 'Resolution', 300);
%%% Create phase current plot
time_ctrl = time_ctrl*1e3;
current_plot_stpwm = figure('Name', 'Phase current measurements with STPWM', ...
    'NumberTitle', 'off');
plot(time_ctrl, i_a);
hold on;
plot(time_ctrl, i_b);
plot(time_ctrl, i_c);
hold off;
ylabel('Phase currents (A)');
xlabel('Time (ms)');
ylim([-2.5 2.5]);
xlim([0 100]);
title('Phase current measurements with STPWM');
legend('Phase a', 'Phase b', 'Phase c');

timestamp = datetime('now', 'Format', 'yyyy-MM-dd_HH-mm-ss');
filename  = sprintf('./plots/current_plot_stpwm_%s.png', char(timestamp));
exportgraphics(current_plot_stpwm, filename, 'Resolution', 300);
%%% Create phase current FFT plot
[f, i_c_fft_magnitude] = fft_oneside_bench(i_c, 10e3);
current_spectrum_stpwm = figure('Name', 'Phase current spectrum with STPWM', 'NumberTitle', 'off');
stem(f, i_c_fft_magnitude);
% xlim([0 3000]);
xlabel('Frequency (Hz)');
ylabel('Amplitude of phase c (A)');
title('Phase current spectrum with STPWM');

timestamp = datetime('now', 'Format', 'yyyy-MM-dd_HH-mm-ss');
filename  = sprintf('./plots/current_spectrum_stpwm_%s.png', char(timestamp));
exportgraphics(current_spectrum_stpwm, filename, 'Resolution', 300);
%%% Create duty cycle plot
duty_cycle_plot_stpwm = figure('Name', 'Duty-cycle computation with STPWM', ...
    'NumberTitle', 'off');
plot(time_ctrl, DT_a);
hold on;
plot(time_ctrl, DT_b);
plot(time_ctrl, DT_c);
hold off;
ylabel('Duty-cycle amplitude');
xlabel('Time (ms)');
ylim([0 1]);
xlim([0 100]);
title('Duty-cycle computation with STPWM');
legend('Phase a', 'Phase b', 'Phase c');

timestamp = datetime('now', 'Format', 'yyyy-MM-dd_HH-mm-ss');
filename  = sprintf('./plots/duty_cycle_plot_stpwm_%s.png', char(timestamp));
exportgraphics(duty_cycle_plot_stpwm, filename, 'Resolution', 300);