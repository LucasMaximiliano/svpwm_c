%% Create phase current FFT plot from osci data



%%% SVPWM
[f_current_svpwm2, i_c_fft_magnitude_svpwm2] = fft_oneside_bench(current_meas_svpwm_low_res, ...
    f_s_osci_svpwm_low_res, 'flattop');
current_spectrum_svpwm2 = figure('Name', 'Phase current spectrum with SVPWM 2', ...
    'NumberTitle', 'off');
stem(f_current_svpwm2, i_c_fft_magnitude_svpwm2);
xlim([0 3000]);
xlabel('Frequency (Hz)');
ylabel('Amplitude of phase c (A)');
title('Phase current spectrum with SVPWM 2');



%%% STPWM
[f_current_stpwm2, i_c_fft_magnitude_stpwm2] = fft_oneside_bench(current_meas_stpwm_low_res, ...
    f_s_osci_stpwm_low_res, 'flattop');
current_spectrum_stpwm2 = figure('Name', 'Phase current spectrum with STPWM 2', ...
    'NumberTitle', 'off');
stem(f_current_stpwm2, i_c_fft_magnitude_stpwm2);
xlim([0 3000]);
xlabel('Frequency (Hz)');
ylabel('Amplitude of phase c (A)');
title('Phase current spectrum with STPWM 2');