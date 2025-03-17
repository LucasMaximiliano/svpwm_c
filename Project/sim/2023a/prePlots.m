%% Run this script before genPlots.m, first for SVPWM and then for STPWM

%%% Uncomment 1st for SVPWM:
%svpwm_voltage_signal = out.u_abc.Data(:, 1);
%[f, svpwm_voltage_fft_magnitude] = fft_oneside(svpwm_voltage_signal, 1/dt);
%save("simData.mat","svpwm_voltage_fft_magnitude");
%[t, svpwm_voltage_snapped] = snap(svpwm_voltage_signal,t_end,1e-2);
%save("simData.mat","svpwm_voltage_snapped",'-append');

%%% Uncomment 2nd for STPWM:
stpwm_voltage_signal = out.u_abc.Data(:, 1);
[f, stpwm_voltage_fft_magnitude] = fft_oneside(stpwm_voltage_signal, 1/dt);
save("simData.mat","stpwm_voltage_fft_magnitude",'-append');
[t, stpwm_voltage_snapped] = snap(stpwm_voltage_signal,t_end,1e-2);
save("simData.mat","stpwm_voltage_snapped",'-append');