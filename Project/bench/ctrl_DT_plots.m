%% Create duty-cycle plot from ctrl data



%%% SVPWM
time_ctrl_svpwm_scaled = time_ctrl_svpwm*1e3;
% Correct ~15% diff. in DT normalization -------
DT_a_svpwm = DT_a_svpwm/1.135 + 0.5*0.135/1.135;
DT_b_svpwm = DT_b_svpwm/1.135 + 0.5*0.135/1.135;
DT_c_svpwm = DT_c_svpwm/1.135 + 0.5*0.135/1.135;
% ----------------------------------------------
duty_cycle_plot_svpwm = figure('Name', 'Duty-cycle computation with SVPWM', ...
    'NumberTitle', 'off');
plot(time_ctrl_svpwm_scaled, DT_a_svpwm);
hold on;
plot(time_ctrl_svpwm_scaled, DT_b_svpwm);
plot(time_ctrl_svpwm_scaled, DT_c_svpwm);
hold off;
ylabel('Duty-cycle amplitude');
xlabel('Time (ms)');
ylim([0 1]);
xlim([0 100]);
title('Duty-cycle computation with SVPWM');
legend('Phase a', 'Phase b', 'Phase c');



%%% STPWM
time_ctrl_stpwm_scaled = time_ctrl_stpwm*1e3;
duty_cycle_plot_stpwm = figure('Name', 'Duty-cycle computation with STPWM', ...
    'NumberTitle', 'off');
plot(time_ctrl_stpwm_scaled, DT_a_stpwm);
hold on;
plot(time_ctrl_stpwm_scaled, DT_b_stpwm);
plot(time_ctrl_stpwm_scaled, DT_c_stpwm);
hold off;
ylabel('Duty-cycle amplitude');
xlabel('Time (ms)');
ylim([0 1]);
xlim([0 100]);
title('Duty-cycle computation with STPWM');
legend('Phase a', 'Phase b', 'Phase c');