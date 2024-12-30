#include <gsl/gsl_linalg.h>
#include "svpwm.h"
#include "config.h"

void compute_duty_cycle(double duty_cycle_arr[], const double v_dq0_arr[], const double theta_elec_rad)
{
    gsl_vector *v_dq0_vec        = gsl_vector_alloc(3); // Voltage reference in d-q-frame             [V]
    gsl_vector *v_alphabeta0_vec = gsl_vector_alloc(3); // Voltage reference in alpha-beta-frame      [V]
    gsl_vector *duty_cycle_vec   = gsl_vector_alloc(8); // Duty cycle for all inverter configurations [s]

    gsl_vector_set(v_dq0_vec, 0, v_dq0_arr[0]);
    gsl_vector_set(v_dq0_vec, 1, v_dq0_arr[1]);
    gsl_vector_set(v_dq0_vec, 2, v_dq0_arr[2]);

    park_to_clark(v_alphabeta0_vec, v_dq0_vec, theta_elec_rad);
    synthesize(duty_cycle_vec, v_alphabeta0_vec, V_DC, T_PWM);

    for (int i = 0; i < 8; i++) {
        duty_cycle_arr[i] = gsl_vector_get(duty_cycle_vec, i);
    }

    gsl_vector_free(v_dq0_vec);
    gsl_vector_free(v_alphabeta0_vec);
    gsl_vector_free(duty_cycle_vec);

    return;
}