%% Create PWM plot from osci data



%%% SVPWM
time_osci_svpwm_high_res_scaled = time_osci_svpwm_high_res*1e6;
pwm_plot_svpwm = figure('Name', 'Phase current and PWM measurements with SVPWM', ...
    'NumberTitle', 'off');
yyaxis left;
plot(time_osci_svpwm_high_res_scaled, pwm_meas_svpwm_high_res);
ylabel('Phase c voltage (V)');
ylim([-350 350]);
yyaxis right;
plot(time_osci_svpwm_high_res_scaled, current_meas_svpwm_high_res);
ylabel('Phase c current (A)');
xlabel('Time (us)');
xlim([-43 100]);
title('PWM period with SVPWM');



%%% STPWM
time_osci_stpwm_high_res_scaled = time_osci_stpwm_high_res*1e6;
pwm_plot_stpwm = figure('Name', 'Phase current and PWM measurements with STPWM', ...
    'NumberTitle', 'off');
yyaxis left;
plot(time_osci_stpwm_high_res_scaled, pwm_meas_stpwm_high_res);
ylabel('Phase c voltage (V)');
ylim([-350 350]);
yyaxis right;
plot(time_osci_stpwm_high_res_scaled, current_meas_stpwm_high_res);
ylabel('Phase c current (A)');
xlabel('Time (us)');
xlim([-43 100]);
title('PWM period with STPWM');