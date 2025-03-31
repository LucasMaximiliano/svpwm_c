%% Create phase current plot from ctrl data



%%% SVPWM
time_ctrl_svpwm_scaled = time_ctrl_svpwm*1e3;
current_plot_svpwm = figure('Name', 'Phase current measurements with SVPWM', ...
    'NumberTitle', 'off');
plot(time_ctrl_svpwm_scaled, i_a_svpwm);
hold on;
plot(time_ctrl_svpwm_scaled, i_b_svpwm);
plot(time_ctrl_svpwm_scaled, i_c_svpwm);
hold off;
ylabel('Phase currents (A)');
xlabel('Time (ms)');
ylim([-2.5 2.5]);
xlim([0 100]);
title('Phase current measurements with SVPWM');
legend('Phase a', 'Phase b', 'Phase c');



%%% STPWM
time_ctrl_stpwm_scaled = time_ctrl_stpwm*1e3;
current_plot_stpwm = figure('Name', 'Phase current measurements with STPWM', ...
    'NumberTitle', 'off');
plot(time_ctrl_stpwm_scaled, i_a_stpwm);
hold on;
plot(time_ctrl_stpwm_scaled, i_b_stpwm);
plot(time_ctrl_stpwm_scaled, i_c_stpwm);
hold off;
ylabel('Phase currents (A)');
xlabel('Time (ms)');
ylim([-2.5 2.5]);
xlim([0 100]);
title('Phase current measurements with STPWM');
legend('Phase a', 'Phase b', 'Phase c');