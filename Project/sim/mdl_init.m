% INITIALIZATION SCRIPT FOR SIMULATION MODEL "motor.slx"
clc;
close all;
clear all;

%% General simulation parameters:
dt    = 5e-6; % Timestep [s]
t_end = 5;    % Duration [s]

%% Grid parameters:
f     = 50;  % Frequency                [Hz]
theta = 0;   % Phase shift of phase 'a' [deg]
U_rms = 100; % RMS voltage              [V]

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

%%  Motor control parameters:
%%% Power electronics:
U_dc = U_N*sqrt(2); % DC-link voltage [V]
%%% V/Hz control:
t_acc   = 3;   % Acceleration time      [s]
f_start = 0;   % Initial ramp frequency [Hz]
f_end   = 30;  % Final ramp frequency   [Hz]
%%% Modulation:
T_PWM = 100e-6; % Period of carrier signal [s]
