%% Create speed plot from ctrl data



%%% SVPWM
speed_plot_svpwm = figure('Name', 'Motor speed measurements with SVPWM', ...
    'NumberTitle', 'off');
plot(time_ctrl_svpwm, 60/(2*pi)*omega_r_svpwm);
hold on;
plot(time_ctrl_svpwm, 60/(2*pi)*omega_r_fil_svpwm);
plot(time_ctrl_svpwm, 1000*ones(length(time_ctrl_svpwm),1), 'LineWidth', 1.75);
hold off;
ylabel('Motor speed (RPM)');
xlabel('Time (s)');
ylim([990 1008]);
xlim([0 10]);
title('Motor speed measurements with SVPWM');
legend('Actual', 'Filtered', 'Reference');



%%% STPWM
speed_plot_stpwm = figure('Name', 'Motor speed measurements with STPWM', ...
    'NumberTitle', 'off');
plot(time_ctrl_stpwm, 60/(2*pi)*omega_r_stpwm);
hold on;
plot(time_ctrl_stpwm, 60/(2*pi)*omega_r_fil_stpwm);
plot(time_ctrl_stpwm, 1000*ones(length(time_ctrl_stpwm),1), 'LineWidth', 1.75);
hold off;
ylabel('Motor speed (RPM)');
xlabel('Time (s)');
ylim([990 1008]);
xlim([0 10]);
title('Motor speed measurements with STPWM');
legend('Actual', 'Filtered', 'Reference');