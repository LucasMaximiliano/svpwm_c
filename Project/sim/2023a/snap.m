function [t, signal] = snap(signal, t_end, delta_t)
% This function creates a snapshot of a sim signal with a duration of
% delta_t [s] assuming the following test conditions:
%   -> speed reference: step to x2 nominal speed @ 0.1s
%   -> load: step to nominal load @ 0.4s
%   -> steady state assumed between 0.5s and end of sim @ t_end [s]
    N       = length(signal);                    % Total number of samples
    t       = 0:(t_end/N):(t_end*(N-1)/N);       % Full sim time array
    t       = t(N/2:(N/2+N/t_end*delta_t));      % Set plot window (x-axis)
    signal  = signal(N/2:(N/2+N/t_end*delta_t)); % Set plot window (y-axis)
end