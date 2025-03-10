#include <gsl/gsl_linalg.h>
#include "svpwm.h"
#include "config.h"

void compute_on_time(double t_abc_arr[], const double v_dq0_arr[], const double theta_elec_rad)
{
    gsl_vector *v_dq0_vec        = gsl_vector_alloc(3); // Voltage reference in d-q-frame         [V]
    gsl_vector *v_alphabeta0_vec = gsl_vector_alloc(3); // Voltage reference in alpha-beta-frame  [V]
    gsl_vector *t_abc_vec        = gsl_vector_alloc(3); // Half the on-time for a, b and c phases [s]

    gsl_vector_set(v_dq0_vec, 0, v_dq0_arr[0]);
    gsl_vector_set(v_dq0_vec, 1, v_dq0_arr[1]);
    gsl_vector_set(v_dq0_vec, 2, v_dq0_arr[2]);

    park_to_clarke(v_alphabeta0_vec, v_dq0_vec, theta_elec_rad);
    synthesize(t_abc_vec, v_alphabeta0_vec, V_DC, T_PWM);

    t_abc_arr[0] = gsl_vector_get(t_abc_vec, 0);
    t_abc_arr[1] = gsl_vector_get(t_abc_vec, 1);
    t_abc_arr[2] = gsl_vector_get(t_abc_vec, 2);

    gsl_vector_free(v_dq0_vec);
    gsl_vector_free(v_alphabeta0_vec);
    gsl_vector_free(t_abc_vec);

    return;
}