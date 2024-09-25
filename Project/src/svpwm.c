#include "svpwm.h"

void inverse_park(gsl_vector *v_abc, gsl_vector *v_dq0, double theta_rad) {
    // This function implements the inverse Park transform for an
    // a-phase to q-axis alignment. Theta is the electric angle.
    double transform_entries[] = {
        sin(theta_rad),            cos(theta_rad),            1,
        sin(theta_rad - 2*M_PI/3), cos(theta_rad - 2*M_PI/3), 1,
        sin(theta_rad + 2*M_PI/3), cos(theta_rad + 2*M_PI/3), 1
    };
    gsl_matrix_view T_view = gsl_matrix_view_array(transform_entries, 3, 3);
    gsl_matrix *T = &T_view.matrix;
    gsl_blas_dgemv(CblasNoTrans, 1, T, v_dq0, 0, v_abc);
    return;
}
