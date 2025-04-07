%% Run this script before genPlots.m

% %%% Uncomment 1st for SVPWM:
% DT_a_svpwm_signal = out.DT_a_svpwm.Data(:, 1);
% DT_b_svpwm_signal = out.DT_b_svpwm.Data(:, 1);
% DT_c_svpwm_signal = out.DT_c_svpwm.Data(:, 1);
% save("simData.mat", "DT_a_svpwm_signal");
% save("simData.mat", "DT_b_svpwm_signal", '-append');
% save("simData.mat", "DT_c_svpwm_signal", '-append');
% 
% svpwm_voltage_signal = out.u_abc.Data(:, 1);
% [~, svpwm_voltage_fft_magnitude] = fft_oneside(svpwm_voltage_signal, 1/dt);
% save("simData.mat", "svpwm_voltage_fft_magnitude", '-append');
% 
% svpwm_current_signal = out.i_abc.Data(:, 1);
% [f, svpwm_current_fft_magnitude] = fft_oneside(svpwm_current_signal, 1/dt);
% save("simData.mat","svpwm_current_fft_magnitude", '-append');
% 
% full_sim_time             = out.ScopeData{1}.Values.Time;
% svpwm_speed_signal        = out.ScopeData{1}.Values.Data(:,1);
% svpwm_speed_reference     = out.ScopeData{1}.Values.Data(:,2);
% svpwm_d_current_signal    = out.ScopeData{2}.Values.Data(:,1);
% svpwm_q_current_signal    = out.ScopeData{2}.Values.Data(:,2);
% svpwm_q_current_reference = out.ScopeData{2}.Values.Data(:,3);
% save("simData.mat", "svpwm_speed_signal", '-append');
% save("simData.mat", "svpwm_speed_reference", '-append');
% save("simData.mat", "svpwm_d_current_signal", '-append');
% save("simData.mat", "svpwm_q_current_signal", '-append');
% save("simData.mat", "svpwm_q_current_reference", '-append');
% 
%%% Uncomment 2nd for STPWM:
DT_a_stpwm_signal = out.DT_a_stpwm.Data(:, 1);
DT_b_stpwm_signal = out.DT_b_stpwm.Data(:, 1);
DT_c_stpwm_signal = out.DT_c_stpwm.Data(:, 1);
save("simData.mat", "DT_a_stpwm_signal", '-append');
save("simData.mat", "DT_b_stpwm_signal", '-append');
save("simData.mat", "DT_c_stpwm_signal", '-append');

stpwm_voltage_signal = out.u_abc.Data(:, 1);
[~, stpwm_voltage_fft_magnitude] = fft_oneside(stpwm_voltage_signal, 1/dt);
save("simData.mat", "stpwm_voltage_fft_magnitude", '-append');

stpwm_current_signal = out.i_abc.Data(:, 1);
[f, stpwm_current_fft_magnitude] = fft_oneside(stpwm_current_signal, 1/dt);
save("simData.mat","stpwm_current_fft_magnitude", '-append');
save("simData.mat","f", '-append');

full_sim_time             = out.ScopeData{1}.Values.Time;
stpwm_speed_signal        = out.ScopeData{1}.Values.Data(:,1);
stpwm_speed_reference     = out.ScopeData{1}.Values.Data(:,2);
stpwm_d_current_signal    = out.ScopeData{2}.Values.Data(:,1);
stpwm_q_current_signal    = out.ScopeData{2}.Values.Data(:,2);
stpwm_q_current_reference = out.ScopeData{2}.Values.Data(:,3);
save("simData.mat", "stpwm_speed_signal", '-append');
save("simData.mat", "stpwm_speed_reference", '-append');
save("simData.mat", "stpwm_d_current_signal", '-append');
save("simData.mat", "stpwm_q_current_signal", '-append');
save("simData.mat", "stpwm_q_current_reference", '-append');

% %%% Uncomment 3rd for PT1 approx of current loop
% full_sim_time             = out.ScopeData{2}.Values.Time;
% ideal_d_current_signal    = out.ScopeData{2}.Values.Data(:,1);
% ideal_q_current_signal    = out.ScopeData{2}.Values.Data(:,2);
% ideal_q_current_reference = out.ScopeData{2}.Values.Data(:,3);
% save("simData.mat", "ideal_d_current_signal", '-append');
% save("simData.mat", "ideal_q_current_signal", '-append');
% save("simData.mat", "ideal_q_current_reference", '-append');