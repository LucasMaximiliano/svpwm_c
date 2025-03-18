%% Run this script before genPlots.m, first for SVPWM and then for STPWM

%%% Uncomment 1st for SVPWM:
%svpwm_voltage_signal = out.u_abc.Data(:, 1);
%[~, svpwm_voltage_fft_magnitude] = fft_oneside(svpwm_voltage_signal, 1/dt);
%save("simData.mat", "svpwm_voltage_fft_magnitude");

%svpwm_current_signal = out.i_abc.Data(:, 1);
%[f, svpwm_current_fft_magnitude] = fft_oneside(svpwm_current_signal, 1/dt);
%save("simData.mat","svpwm_current_fft_magnitude", '-append');

%[t, svpwm_voltage_snapped] = snap(svpwm_voltage_signal, t_end, 1e-2);
%save("simData.mat", "svpwm_voltage_snapped", '-append');

%full_sim_time             = out.ScopeData{1}.Values.Time;
%svpwm_speed_signal        = out.ScopeData{1}.Values.Data(:,1);
%svpwm_speed_reference     = out.ScopeData{1}.Values.Data(:,2);
%svpwm_d_current_signal    = out.ScopeData{2}.Values.Data(:,1);
%svpwm_q_current_signal    = out.ScopeData{2}.Values.Data(:,2);
%svpwm_q_current_reference = out.ScopeData{2}.Values.Data(:,3);
%save("simData.mat", "svpwm_speed_signal", '-append');
%save("simData.mat", "svpwm_speed_reference", '-append');
%save("simData.mat", "svpwm_d_current_signal", '-append');
%save("simData.mat", "svpwm_q_current_signal", '-append');
%save("simData.mat", "svpwm_q_current_reference", '-append');

%%% Uncomment 2nd for STPWM:
stpwm_voltage_signal = out.u_abc.Data(:, 1);
[~, stpwm_voltage_fft_magnitude] = fft_oneside(stpwm_voltage_signal, 1/dt);
save("simData.mat", "stpwm_voltage_fft_magnitude", '-append');

stpwm_current_signal = out.i_abc.Data(:, 1);
[f, stpwm_current_fft_magnitude] = fft_oneside(stpwm_current_signal, 1/dt);
save("simData.mat","stpwm_current_fft_magnitude", '-append');

[t, stpwm_voltage_snapped] = snap(stpwm_voltage_signal, t_end, 1e-2);
save("simData.mat", "stpwm_voltage_snapped", '-append');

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