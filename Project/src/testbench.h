#ifndef _TESTBENCH_H_
#define _TESTBENCH_H_

#include <math.h>
#include <stdio.h>

void vectorMul(const size_t R, const double *v, const double a, double *result);
void vectorSum(const size_t R, const double *v, const double *w, double *result);
void matrixMul(const size_t R1, const size_t C1, const size_t R2, const double A[R1][C1],
 const double v[R2], double result[R1]);
double norm2(const size_t R, const double *v);
//void compute_on_time_bench(double on_time_arr[], const double v_dq0_arr[], const double theta_elec_rad);
void park_to_clarke_bench(double *v_alphabeta0, const double *v_dq0, const double theta_rad);
void synthesize_bench(double *t_abc, const double *v_alphabeta0, const double V_dc, const double T_pwm);

#endif