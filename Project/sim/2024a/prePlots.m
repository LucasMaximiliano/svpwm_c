%% Run this script before genPlots.m, first for SVPWM and then for STPWM

current_signal = out.i_abc.Data(:, 1);

%%% Uncomment for SVPWM:
[f, svpwm_current_fft_magnitude] = fft_oneside(current_signal, 1/dt);
save("simData.mat","svpwm_current_fft_magnitude");

%%% Uncomment for STPWM:
%[f, stpwm_current_fft_magnitude] = fft_oneside(current_signal, 1/dt);
%save("simData.mat","stpwm_current_fft_magnitude", '-append');