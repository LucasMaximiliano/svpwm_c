#include "svpwm.h"

void inverse_park(gsl_vector *v_abc, const gsl_vector *v_dq0, const double theta_rad) {
    // This function implements the inverse Park transform for an
    // a-phase to q-axis alignment. Theta is the electric angle.
    double transform_entries[] = {
        sin(theta_rad),            cos(theta_rad),            1,
        sin(theta_rad - 2*M_PI/3), cos(theta_rad - 2*M_PI/3), 1,
        sin(theta_rad + 2*M_PI/3), cos(theta_rad + 2*M_PI/3), 1
    };
    const gsl_matrix_view T_view = gsl_matrix_view_array(transform_entries, 3, 3);
    const gsl_matrix *T = &T_view.matrix;
    gsl_blas_dgemv(CblasNoTrans, 1, T, v_dq0, 0, v_abc);
    return;
}

void park_to_clark(gsl_vector *v_alphabeta0, const gsl_vector *v_dq0, const double theta_rad) {
    // This function implements the Park to Clark transform for an
    // a-phase to q-axis alignment. Theta is the electric angle.
    double transform_entries[] = {
        sin(theta_rad), cos(theta_rad), 0,
       -cos(theta_rad), sin(theta_rad), 0,
        0,              0,              1
    };
    const gsl_matrix_view T_view = gsl_matrix_view_array(transform_entries, 3, 3);
    const gsl_matrix *T = &T_view.matrix;
    gsl_blas_dgemv(CblasNoTrans, 1, T, v_dq0, 0, v_alphabeta0);
    return;
}

void vector_projection(gsl_vector *proj, const gsl_vector *a, const gsl_vector *b) {
    // This function calculates the vector projection of
    // vector a onto vector b.
    double scalar;
    gsl_blas_ddot(a, b, &scalar);
    scalar *= 1 / pow(gsl_blas_dnrm2(b), 2);
    gsl_vector_memcpy(proj, b);
    gsl_vector_scale(proj, scalar);
    return;
}

void space_vector(gsl_vector *space_vector, const gsl_vector *v_abc) {
    // This function transforms a 3-phase voltage system
    // in the time domain to its space vector form.
    double transform_entries[] = {
        1,  cos(2*M_PI/3), cos(2*M_PI/3),
        0, -sin(2*M_PI/3), sin(2*M_PI/3)
    };
    const gsl_matrix_view T_view = gsl_matrix_view_array(transform_entries, 2, 3);
    const gsl_matrix *T = &T_view.matrix;
    gsl_blas_dgemv(CblasNoTrans, 1, T, v_abc, 0, space_vector);
    return;
}