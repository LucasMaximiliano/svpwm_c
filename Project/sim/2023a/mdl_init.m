% INITIALIZATION SCRIPT FOR SIMULATION MODEL "motor.slx"
clc;
close all;
clear all;

%% General simulation parameters:
dt    = 1e-6; % Timestep [s]
t_end = 1;    % Duration [s]

%%  Motor parameters:
%%% Rated values:
P_mN = 2760; % Nominal mechanical power    [W]
I_N  = 6.3;  % Nominal current             [A]
U_N  = 380;  % Nominal voltage (line-line) [V]
M_N  = 8.8;  % Nominal torque              [Nm]
f_N  = 150;  % Nominal frequency           [Hz]
n_N  = 3000; % Nominal speed               [RPM]

%%% Electrical:
R_s = 0.95;   % Stator resistance [Ohm]
L_s = 0.0096; % Stator inductance [H]

%%% Mechanical:
J      = 6.2e-4; % Rotor moment of inertia       [kg*m^2]
Psi_pm = 0.26;   % Permanent magnet flux linkage [Vs]
p      = 3;      % Pole pair number

%%   Motor control parameters:
%%%  Power electronics:
U_dc  = 400*sqrt(2); % DC-link voltage [V]
T_PWM = 100e-6;      % Period of carrier signal [s]
%%%  V/Hz control:
t_acc   = 3/5*t_end;   % Acceleration time      [s]
f_start = 0;           % Initial ramp frequency [Hz]
f_end   = 30;          % Final ramp frequency   [Hz]
%%%  FOC control:
K_inv      = 2*U_dc/3;  % Inverter model (PT1) gain
                      % (SVPWM: 2*U_dc/3, STPWM: U_dc/2, ideal case: 1)
Tau_inv    = T_PWM;   % Inverter model (PT1) time constant [s]
K_m        = 1/R_s;   % Motor model (PT1) gain
Tau_m      = L_s/R_s; % Motor model (PT1) time constant    [s]
%%%% Current loop:
K_isense   = 1;            % Current filter model (PT1) gain
Tau_isense = 1e-4;         % Current filter model (PT1) time constant  [s]
K_ip       = L_s/(2*(Tau_inv+Tau_isense)*K_inv);
                           % Current controller (PI) proportional gain
K_ii       = K_ip*R_s/L_s; % Current controller (PI) integral gain
%%%% Speed loop:
K_omegasense   = 1;    % Speed filter model (PT1) gain
Tau_omegasense = 1e-4; % Speed filter model (PT1) time constant [s]
K_omegap       = J/(3*p*Psi_pm*(2*Tau_inv+Tau_isense+Tau_omegasense));
                       % Speed controller (PI) proportional gain
K_omegai       = K_omegap/(4*(2*Tau_inv+Tau_isense+Tau_omegasense));
                       % Speed controller (PI) integral gain