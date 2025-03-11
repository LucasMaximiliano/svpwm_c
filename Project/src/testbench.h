#ifndef _TESTBENCH_H_
#define _TESTBENCH_H_

#include <math.h>
#include <stdio.h>

void matrixMul(const size_t R1, const size_t C1, const size_t R2, const double A[R1][C1],
 const double v[R2], double result[R1]);
double norm2(const size_t R, const double *v);
//void compute_on_time(double on_time_arr[], const double v_dq0_arr[], const double theta_elec_rad);
//void park_to_clarke(gsl_vector *v_alphabeta0, const gsl_vector *v_dq0, const double theta_rad);
//void synthesize(gsl_vector *on_time_vec, const gsl_vector *v_alphabeta0, const double V_dc, const double T_pwm);

#endif