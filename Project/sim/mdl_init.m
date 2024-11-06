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
U_rms = 24;  % RMS voltage              [V]

%%  Motor control parameters:
%%% V/Hz control:
t_acc   = 3;   % Acceleration time [s]
f_start = 0;   % Initial frequency [Hz]

%%  Motor parameters:
%%% Rated values:
P_mN = 750;  % Nominal mechanical power [W]
I_N  = 5;    % Nominal current          [A]
M_N  = 2.39; % Nominal torque           [Nm]
n_N  = 3000; % Nominal speed            [RPM]

%%% Electrical:
R_s = 0.43;   % Stator resistance [Ohm]
L_s = 0.0026; % Stator inductance [H]

%%% Mechanical:
J      = 1.3e-4; % Rotor moment of inertia       [kg*m^2]
Psi_pm = 0.0569; % Permanent magnet flux linkage [Vs]
p      = 4;      % Pole pair number