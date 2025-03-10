#ifndef _SVPWM_H_
#define _SVPWM_H_

#include <gsl/gsl_linalg.h>

void park_to_clarke(gsl_vector *v_alphabeta0, const gsl_vector *v_dq0, const double theta_rad);
void synthesize(gsl_vector *on_time_vec, const gsl_vector *v_alphabeta0, const double V_dc, const double T_pwm);
void compute_on_time(double on_time_arr[], const double v_dq0_arr[], const double theta_elec_rad);

#endif