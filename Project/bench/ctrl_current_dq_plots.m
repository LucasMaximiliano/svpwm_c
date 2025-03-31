%% Create dq-current plot from ctrl data



%%% SVPWM
current_dq_plot_svpwm = figure('Name', 'q-Current measurements with SVPWM', ...
    'NumberTitle', 'off');
plot(time_ctrl_svpwm, i_q_svpwm);
hold on;
plot(time_ctrl_svpwm, i_q_ref_svpwm);
hold off;
ylabel('q-Current (A)');
xlabel('Time (s)');
ylim([1 1.7]);
xlim([0 10]);
title('q-Current measurements with SVPWM');
legend('Actual', 'Reference');



%%% STPWM
current_dq_plot_stpwm = figure('Name', 'q-Current measurements with STPWM', ...
    'NumberTitle', 'off');
plot(time_ctrl_stpwm, i_q_stpwm);
hold on;
plot(time_ctrl_stpwm, i_q_ref_stpwm);
hold off;
ylabel('q-Current (A)');
xlabel('Time (s)');
ylim([1 1.7]);
xlim([0 10]);
title('q-Current measurements with STPWM');
legend('Actual', 'Reference');