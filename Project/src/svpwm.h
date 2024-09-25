#ifndef _SVPWM_H_
#define _SVPWM_H_

#include <gsl/gsl_linalg.h>

void inverse_park(gsl_vector *v_abc, gsl_vector *v_dq0, double theta);

#endif