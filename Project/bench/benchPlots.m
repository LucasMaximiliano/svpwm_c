% This script processes & plots the experimental data exported from
% the test-bench.

close all;
clear;

%% Settings
logging = false;

%% Extract data from .csv files
%%% Extract SVPWM data
current_channel_svpwm_high_res = readmatrix("data/28.03/phase-c-current_svpwm_high_res.csv");
current_channel_svpwm_low_res  = readmatrix("data/28.03/phase-c-current_svpwm_low_res.csv");
pwm_channel_svpwm_high_res     = readmatrix("data/28.03/phase-c-pwm_svpwm_high_res.csv");
pwm_channel_svpwm_low_res      = readmatrix("data/28.03/phase-c-pwm_svpwm_low_res.csv");

ultrazohm_data_svpwm = readmatrix("data/28.03/ultrazohm_svpwm1.csv");
time_ctrl_svpwm      = ultrazohm_data_svpwm(:,1);
i_a_svpwm            = ultrazohm_data_svpwm(:,2);
i_b_svpwm            = ultrazohm_data_svpwm(:,3);
i_c_svpwm            = ultrazohm_data_svpwm(:,4);
omega_r_svpwm        = ultrazohm_data_svpwm(:,6);
omega_r_fil_svpwm    = ultrazohm_data_svpwm(:,7);
i_d_ref_svpwm        = ultrazohm_data_svpwm(:,11);
i_q_ref_svpwm        = ultrazohm_data_svpwm(:,12);
i_d_svpwm            = ultrazohm_data_svpwm(:,13);
i_q_svpwm            = ultrazohm_data_svpwm(:,14);
DT_a_svpwm           = ultrazohm_data_svpwm(:,17);
DT_b_svpwm           = ultrazohm_data_svpwm(:,18);
DT_c_svpwm           = ultrazohm_data_svpwm(:,19);

%%% Extract STPWM data
current_channel_stpwm_high_res = readmatrix("data/28.03/phase-c-current_stpwm_high_res.csv");
current_channel_stpwm_low_res  = readmatrix("data/28.03/phase-c-current_stpwm_low_res.csv");
pwm_channel_stpwm_high_res     = readmatrix("data/28.03/phase-c-pwm_stpwm_high_res.csv");
pwm_channel_stpwm_low_res      = readmatrix("data/28.03/phase-c-pwm_stpwm_low_res.csv");

ultrazohm_data_stpwm = readmatrix("data/28.03/ultrazohm_stpwm1.csv");
time_ctrl_stpwm      = ultrazohm_data_stpwm(:,1);
i_a_stpwm            = ultrazohm_data_stpwm(:,2);
i_b_stpwm            = ultrazohm_data_stpwm(:,3);
i_c_stpwm            = ultrazohm_data_stpwm(:,4);
omega_r_stpwm        = ultrazohm_data_stpwm(:,6);
omega_r_fil_stpwm    = ultrazohm_data_stpwm(:,7);
i_d_ref_stpwm        = ultrazohm_data_stpwm(:,11);
i_q_ref_stpwm        = ultrazohm_data_stpwm(:,12);
i_d_stpwm            = ultrazohm_data_stpwm(:,13);
i_q_stpwm            = ultrazohm_data_stpwm(:,14);
DT_a_stpwm           = ultrazohm_data_stpwm(:,8);
DT_b_stpwm           = ultrazohm_data_stpwm(:,9);
DT_c_stpwm           = ultrazohm_data_stpwm(:,10);

%% Clean data (remove title, NaN entries, sort vectors, reset time axis)
%%% Clean SVPWM data
time_osci_svpwm_high_res    = current_channel_svpwm_high_res(3:end, 1);
time_osci_svpwm_low_res     = current_channel_svpwm_low_res(3:end, 1);
f_s_osci_svpwm_high_res     = 1 / (time_osci_svpwm_high_res(100,1) - time_osci_svpwm_high_res(99,1));
f_s_osci_svpwm_low_res      = 1 / (time_osci_svpwm_low_res(100,1) - time_osci_svpwm_low_res(99,1));
current_meas_svpwm_high_res = current_channel_svpwm_high_res(3:end, 2);
current_meas_svpwm_low_res  = current_channel_svpwm_low_res(3:end, 2);
pwm_meas_svpwm_high_res     = pwm_channel_svpwm_high_res(3:end, 2);
pwm_meas_svpwm_low_res      = pwm_channel_svpwm_low_res(3:end, 2);

time_ctrl_svpwm             = time_ctrl_svpwm - time_ctrl_svpwm(1);
f_s_ctrl_svpwm              = 1 / (time_ctrl_svpwm(100,1) - time_ctrl_svpwm(99,1));
%%% Clean STPWM data
time_osci_stpwm_high_res    = current_channel_stpwm_high_res(3:end, 1);
time_osci_stpwm_low_res     = current_channel_stpwm_low_res(3:end, 1);
f_s_osci_stpwm_high_res     = 1 / (time_osci_stpwm_high_res(100,1) - time_osci_stpwm_high_res(99,1));
f_s_osci_stpwm_low_res      = 1 / (time_osci_stpwm_low_res(100,1) - time_osci_stpwm_low_res(99,1));
current_meas_stpwm_high_res = current_channel_stpwm_high_res(3:end, 2);
current_meas_stpwm_low_res  = current_channel_stpwm_low_res(3:end, 2);
pwm_meas_stpwm_high_res     = pwm_channel_stpwm_high_res(3:end, 2);
pwm_meas_stpwm_low_res      = pwm_channel_stpwm_low_res(3:end, 2);

time_ctrl_stpwm             = time_ctrl_stpwm - time_ctrl_stpwm(1);
f_s_ctrl_stpwm              = 1 / (time_ctrl_stpwm(100,1) - time_ctrl_stpwm(99,1));

%% Create plots
osci_pwm_plots
osci_pwm_fft_plots
% osci_current_fft_plots
ctrl_current_plots
ctrl_current_fft_plots
ctrl_current_dq_plots
ctrl_speed_plots
ctrl_DT_plots

%% Logging
if logging == true
    
    timestamp = datetime('now', 'Format', 'yyyy-MM-dd_HH-mm-ss');
    
    %%% SVPWM
    filename  = sprintf('./plots/pwm_plot_svpwm_%s.png', char(timestamp));
    exportgraphics(pwm_plot_svpwm, filename, 'Resolution', 300);

    filename  = sprintf('./plots/voltage_spectrum_svpwm_%s.png', char(timestamp));
    exportgraphics(voltage_spectrum_svpwm, filename, 'Resolution', 300);

    filename  = sprintf('./plots/speed_plot_svpwm_%s.png', char(timestamp));
    exportgraphics(speed_plot_svpwm, filename, 'Resolution', 300);
    
    filename  = sprintf('./plots/current_dq_plot_svpwm_%s.png', char(timestamp));
    exportgraphics(current_dq_plot_svpwm, filename, 'Resolution', 300);
    
    filename  = sprintf('./plots/current_plot_svpwm_%s.png', char(timestamp));
    exportgraphics(current_plot_svpwm, filename, 'Resolution', 300);
    
    filename  = sprintf('./plots/current_spectrum_svpwm_%s.png', char(timestamp));
    exportgraphics(current_spectrum_svpwm, filename, 'Resolution', 300);
    
    filename  = sprintf('./plots/duty_cycle_plot_svpwm_%s.png', char(timestamp));
    exportgraphics(duty_cycle_plot_svpwm, filename, 'Resolution', 300);

    %%% STPWM
    filename  = sprintf('./plots/pwm_plot_stpwm_%s.png', char(timestamp));
    exportgraphics(pwm_plot_stpwm, filename, 'Resolution', 300);

    filename  = sprintf('./plots/voltage_spectrum_stpwm_%s.png', char(timestamp));
    exportgraphics(voltage_spectrum_stpwm, filename, 'Resolution', 300);

    filename  = sprintf('./plots/speed_plot_stpwm_%s.png', char(timestamp));
    exportgraphics(speed_plot_stpwm, filename, 'Resolution', 300);

    filename  = sprintf('./plots/current_dq_plot_stpwm_%s.png', char(timestamp));
    exportgraphics(current_dq_plot_stpwm, filename, 'Resolution', 300);
    
    filename  = sprintf('./plots/current_plot_stpwm_%s.png', char(timestamp));
    exportgraphics(current_plot_stpwm, filename, 'Resolution', 300);

    filename  = sprintf('./plots/current_spectrum_stpwm_%s.png', char(timestamp));
    exportgraphics(current_spectrum_stpwm, filename, 'Resolution', 300);

    filename  = sprintf('./plots/duty_cycle_plot_stpwm_%s.png', char(timestamp));
    exportgraphics(duty_cycle_plot_stpwm, filename, 'Resolution', 300);
end