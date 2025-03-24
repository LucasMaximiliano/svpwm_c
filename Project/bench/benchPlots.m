% This script processes & plots the experimental data exported from
% the test-bench.

close all;

%%  Oscilloscope
%%% Extract data from .csv files
current_channel = readmatrix("data/phase-c-current.csv");
pwm_channel     = readmatrix("data/phase-c-pwm.csv");
%%% Get rid of title and other NaN entries
time_osci = current_channel(3:end, 1);
current_meas = current_channel(3:end, 2);
pwm_meas     = pwm_channel(3:end, 2);
%%% Set plot window from -43us to 100us (T_PWM = 100us)
start_index_osci  = find(abs(time_osci - (-43e-6)) < 1e-6, 1, 'first');
finish_index_osci = find(abs(time_osci - 100e-6) < 1e-6, 1, 'first');
range_osci = start_index_osci:finish_index_osci;
%%% Create PWM plot
time_osci = time_osci*1e6;
pwm_plot = figure('Name', 'Phase current and PWM measurements with SVPWM', ...
    'NumberTitle', 'off');
yyaxis left;
plot(time_osci(range_osci), pwm_meas(range_osci));
ylabel('Phase c voltage (V)');
yyaxis right;
plot(time_osci(range_osci), current_meas(range_osci));
ylabel('Phase c current (A)');
xlabel('Time (us)');
title('PWM period with SVPWM');
axis padded;

timestamp = datetime('now', 'Format', 'yyyy-MM-dd_HH-mm-ss');
filename  = sprintf('./plots/pwm_plot_%s.png', char(timestamp));
exportgraphics(pwm_plot, filename, 'Resolution', 300);

%%  UltraZohm
%%% Extract data from .csv file
ultrazohm_data = readmatrix("data/ultrazohm.csv");
time_ctrl = ultrazohm_data(:,1);
i_a       = ultrazohm_data(:,2);
i_b       = ultrazohm_data(:,3);
i_c       = ultrazohm_data(:,4);
DT_a      = ultrazohm_data(:,17);
DT_b      = ultrazohm_data(:,18);
DT_c      = ultrazohm_data(:,19);
%%% Reset time axis
time_ctrl = time_ctrl - time_ctrl(1);
%%% Set plot window from 0s to 100ms
start_index_ctrl  = find(abs(time_ctrl - 0) < 1e-6, 1, 'first');
finish_index_ctrl = find(abs(time_ctrl - 100e-3) < 1e-6, 1, 'first');
range_ctrl = start_index_ctrl:finish_index_ctrl;
%%% Create phase current plot
time_ctrl = time_ctrl*1e3;
current_plot = figure('Name', 'Phase current measurements with SVPWM', ...
    'NumberTitle', 'off');
plot(time_ctrl(range_ctrl), i_a(range_ctrl));
hold on;
plot(time_ctrl(range_ctrl), i_b(range_ctrl));
plot(time_ctrl(range_ctrl), i_c(range_ctrl));
hold off;
ylabel('Phase currents (A)');
xlabel('Time (ms)');
title('Phase current measurements with SVPWM');
legend('Phase a', 'Phase b', 'Phase c');
axis padded;

timestamp = datetime('now', 'Format', 'yyyy-MM-dd_HH-mm-ss');
filename  = sprintf('./plots/current_plot_%s.png', char(timestamp));
exportgraphics(current_plot, filename, 'Resolution', 300);
%%% Create duty cycle plot
duty_cycle_plot = figure('Name', 'Duty-cycle computation with SVPWM', ...
    'NumberTitle', 'off');
plot(time_ctrl(range_ctrl), DT_a(range_ctrl));
hold on;
plot(time_ctrl(range_ctrl), DT_b(range_ctrl));
plot(time_ctrl(range_ctrl), DT_c(range_ctrl));
hold off;
ylabel('Duty-cycle amplitude');
xlabel('Time (ms)');
title('Duty-cycle computation with SVPWM');
legend('Phase a', 'Phase b', 'Phase c');
axis padded;

timestamp = datetime('now', 'Format', 'yyyy-MM-dd_HH-mm-ss');
filename  = sprintf('./plots/duty_cycle_plot_%s.png', char(timestamp));
exportgraphics(duty_cycle_plot, filename, 'Resolution', 300);