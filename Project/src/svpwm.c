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

void synthesize(gsl_vector *duty_cycle, const gsl_vector *v_alphabeta0, const double U_dc) {
    // This function calculates the duty cycle for the a, b and c phases
    // based on a desired inverter output voltage in the alpha-beta frame.
    double phi;
    gsl_vector *v_alphabeta = gsl_vector_alloc(2);
    gsl_vector *v0          = gsl_vector_alloc(2);
    gsl_vector *v1          = gsl_vector_alloc(2);
    gsl_vector *v2          = gsl_vector_alloc(2);
    gsl_vector *v3          = gsl_vector_alloc(2);
    gsl_vector *v4          = gsl_vector_alloc(2);
    gsl_vector *v5          = gsl_vector_alloc(2);
    gsl_vector *v6          = gsl_vector_alloc(2);
    gsl_vector *v7          = gsl_vector_alloc(2);
    gsl_vector *proj1       = gsl_vector_alloc(2);
    gsl_vector *proj2       = gsl_vector_alloc(2);

    gsl_vector_set(v_alphabeta, 0, gsl_vector_get(v_alphabeta0, 0)); // Remove redundant 0 component in 3rd dim
    gsl_vector_set(v_alphabeta, 1, gsl_vector_get(v_alphabeta0, 1));
    gsl_vector_set(v0, 0,  0);                                       // 000 - zero vector (alpha-beta)
    gsl_vector_set(v0, 1,  0);
    gsl_vector_set(v1, 0,  U_dc*1);                                  // 001 - phase +a    (alpha-beta)
    gsl_vector_set(v1, 1,  0);
    gsl_vector_set(v2, 0, -U_dc*cos(M_PI/3));                        // 010 - phase +c    (alpha-beta)
    gsl_vector_set(v2, 1,  U_dc*sin(M_PI/3));
    gsl_vector_set(v3, 0,  U_dc*cos(M_PI/3));                        // 011 - phase -b    (alpha-beta)
    gsl_vector_set(v3, 1,  U_dc*sin(M_PI/3));
    gsl_vector_set(v4, 0, -U_dc*cos(M_PI/3));                        // 100 - phase +b    (alpha-beta)
    gsl_vector_set(v4, 1, -U_dc*sin(M_PI/3));
    gsl_vector_set(v5, 0,  U_dc*cos(M_PI/3));                        // 101 - phase -c    (alpha-beta)
    gsl_vector_set(v5, 1, -U_dc*sin(M_PI/3));
    gsl_vector_set(v6, 0, -U_dc*1);                                  // 110 - phase -a    (alpha-beta)
    gsl_vector_set(v6, 1,  0);
    gsl_vector_set(v7, 0,  0);                                       // 111 - zero vector (alpha-beta)
    gsl_vector_set(v7, 1,  0);

    phi = atan2(gsl_vector_get(v_alphabeta, 1), gsl_vector_get(v_alphabeta, 0));
    if(0 <= phi && phi < M_PI/3) {
        // Sector 1
        vector_projection(proj1, v_alphabeta, v1);
        vector_projection(proj2, v_alphabeta, v3);
        // ...
    } else if(M_PI/3 <= phi && phi < 2*M_PI/3) {
        // Sector 2
        vector_projection(proj1, v_alphabeta, v3);
        vector_projection(proj2, v_alphabeta, v2);
        // ...
    } else if(2*M_PI/3 <= phi && phi < M_PI) {
        // Sector 3
        vector_projection(proj1, v_alphabeta, v2);
        vector_projection(proj2, v_alphabeta, v6);
        // ...
    } else if(M_PI <= phi && phi < 4*M_PI/3) {
        // Sector 4
        vector_projection(proj1, v_alphabeta, v6);
        vector_projection(proj2, v_alphabeta, v4);
        // ...
    } else if(4*M_PI/3 <= phi && phi < 5*M_PI/3) {
        // Sector 5
        vector_projection(proj1, v_alphabeta, v4);
        vector_projection(proj2, v_alphabeta, v5);
        // ...
    } else if(5*M_PI/3 <= phi && phi < 2*M_PI) {
        // Sector 6
        vector_projection(proj1, v_alphabeta, v5);
        vector_projection(proj2, v_alphabeta, v1);
        // ...
    } else {
        printf("ERROR: Synthesizer failure: Phi out of range");
    }

    return;
}