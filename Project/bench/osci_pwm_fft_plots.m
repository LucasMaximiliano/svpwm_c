%% Create PWM FFT plot from osci data



%%% SVPWM
[f_pwm_svpwm, pwm_fft_magnitude_svpwm] = fft_oneside_bench(pwm_meas_svpwm_low_res, ...
    f_s_osci_svpwm_low_res, 'flattop');
voltage_spectrum_svpwm = figure('Name', 'Phase voltage spectrum with SVPWM', 'NumberTitle', 'off');
stem(f_pwm_svpwm, pwm_fft_magnitude_svpwm);
xlim([0 3000]);
xlabel('Frequency (Hz)');
ylabel('Amplitude of phase c (V)');
title('Phase voltage spectrum with SVPWM');



%%% STPWM
[f_pwm_stpwm, pwm_fft_magnitude_stpwm] = fft_oneside_bench(pwm_meas_stpwm_low_res, ...
    f_s_osci_stpwm_low_res, 'flattop');
voltage_spectrum_stpwm = figure('Name', 'Phase voltage spectrum with STPWM', 'NumberTitle', 'off');
stem(f_pwm_stpwm, pwm_fft_magnitude_stpwm);
xlim([0 3000]);
xlabel('Frequency (Hz)');
ylabel('Amplitude of phase c (V)');
title('Phase voltage spectrum with STPWM');