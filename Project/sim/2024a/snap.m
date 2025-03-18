function [t, signal] = snap(signal, t_end, delta_t)
% This function creates a snapshot of a sim signal with a duration of
% delta_t [s] assuming the steady-state after half of sim time.
    N       = length(signal);                    % Total number of samples
    t       = 0:(t_end/N):(t_end*(N-1)/N);       % Full sim time array
    t       = t(N/2:(N/2+N/t_end*delta_t));      % Set plot window (x-axis)
    signal  = signal(N/2:(N/2+N/t_end*delta_t)); % Set plot window (y-axis)
end