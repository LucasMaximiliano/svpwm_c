#ifndef _SVPWM_H_
#define _SVPWM_H_

#include <gsl/gsl_linalg.h>

void inverse_park(gsl_vector *v_abc, const gsl_vector *v_dq0, const double theta);
void park_to_clark(gsl_vector *v_alphabeta0, const gsl_vector *v_dq0, const double theta_rad);
void vector_projection(gsl_vector *proj, const gsl_vector *a, const gsl_vector *b);
void space_vector(gsl_vector *space_vector, const gsl_vector *v_abc);
void synthesize(gsl_vector *T_on, const gsl_vector *v_alphabeta0, const double V_dc, const double T_pwm);
void compute_duty_cycle(double duty_cycle_arr[], const double v_dq0_arr[], const double theta_elec_rad);

#endif