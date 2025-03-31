%% Create phase current FFT plot from ctrl data



%%% SVPWM
[f_current_svpwm, i_c_fft_magnitude_svpwm] = fft_oneside_bench(i_c_svpwm, ...
    f_s_ctrl_svpwm, 'flattop');
current_spectrum_svpwm = figure('Name', 'Phase current spectrum with SVPWM', ...
    'NumberTitle', 'off');
stem(f_current_svpwm, i_c_fft_magnitude_svpwm);
xlim([0 3000]);
xlabel('Frequency (Hz)');
ylabel('Amplitude of phase c (A)');
title('Phase current spectrum with SVPWM');



%%% STPWM
[f_current_stpwm, i_c_fft_magnitude_stpwm] = fft_oneside_bench(i_c_stpwm, ...
    f_s_ctrl_svpwm, 'flattop');
current_spectrum_stpwm = figure('Name', 'Phase current spectrum with STPWM', ...
    'NumberTitle', 'off');
stem(f_current_stpwm, i_c_fft_magnitude_stpwm);
xlim([0 3000]);
xlabel('Frequency (Hz)');
ylabel('Amplitude of phase c (A)');
title('Phase current spectrum with STPWM');