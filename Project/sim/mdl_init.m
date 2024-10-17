% INITIALIZATION SCRIPT FOR SIMULATION MODEL "motor.slx"
clc;
close all;
clear all;

%% General simulation parameters:
dt    = 5e-6; % Timestep [s]
t_end = 1;    % Duration [s]

%% Grid parameters:
f     = 50;  % Frequency   [Hz]
U_rms = 400; % RMS voltage [V]

%%  Motor parameters:
%%% Electrical:
R_s = 1; % Stator resistance [Ohm]
L_s = 1; % Stator inductance [H]

%%% Mechanical:
M_N    = 1; % Nominal torque          [Nm]
J      = 1; % Rotor moment of inertia [kg*m^2]
C_M    = 1; % Motor constant
Psi_pm = 1; % Permanent magnet flux linkage
p      = 1; % Pole pair number