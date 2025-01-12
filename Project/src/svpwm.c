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

void synthesize(gsl_vector *T_on, const gsl_vector *v_alphabeta0, const double V_dc, const double T_pwm) {
    // This function calculates the duty cycle for each inverter configuration during half
    // a switching period based on a desired output voltage in the alpha-beta frame.
    const double V_ref   = gsl_blas_dnrm2(v_alphabeta0);
    const double phi_ref = atan2(gsl_vector_get(v_alphabeta0, 1), gsl_vector_get(v_alphabeta0, 0));
    const double tau     = sqrt(3)/2 * V_ref/V_dc * T_pwm/2;
    
    gsl_vector_set_zero(T_on);
    
    if(0 <= phi_ref && phi_ref < M_PI/3) {
        // Sector 1
        double t1 = tau * cos(phi_ref+M_PI/6);
        double t3 = tau * cos(phi_ref-M_PI_2);
        double t0 = (T_pwm/2.0 - t1 - t3)/2.0;
        double t7 = (T_pwm/2.0 - t1 - t3)/2.0;
        gsl_vector_set(T_on, 0, t0);
        gsl_vector_set(T_on, 1, t1);
        gsl_vector_set(T_on, 3, t3);
        gsl_vector_set(T_on, 7, t7);
    } else if(M_PI/3 <= phi_ref && phi_ref < 2*M_PI/3) {
        // Sector 2
        double t3 = tau * cos(phi_ref-M_PI/6);
        double t2 = tau * cos(phi_ref-5*M_PI/6);
        double t0 = (T_pwm/2.0 - t3 - t2)/2.0;
        double t7 = (T_pwm/2.0 - t3 - t2)/2.0;
        gsl_vector_set(T_on, 0, t0);
        gsl_vector_set(T_on, 2, t2);
        gsl_vector_set(T_on, 3, t3);
        gsl_vector_set(T_on, 7, t7);
    } else if(2*M_PI/3 <= phi_ref && phi_ref < M_PI) {
        // Sector 3
        double t2 = tau * cos(phi_ref-M_PI_2);
        double t6 = tau * cos(phi_ref-7*M_PI/6);
        double t0 = (T_pwm/2.0 - t2 - t6)/2.0;
        double t7 = (T_pwm/2.0 - t2 - t6)/2.0;
        gsl_vector_set(T_on, 0, t0);
        gsl_vector_set(T_on, 2, t2);
        gsl_vector_set(T_on, 6, t6);
        gsl_vector_set(T_on, 7, t7);
    } else if(-M_PI <= phi_ref && phi_ref < -2*M_PI/3) {
        // Sector 4
        double t6 = tau * cos(phi_ref-5*M_PI/6);
        double t4 = tau * cos(phi_ref-3*M_PI_2);
        double t0 = (T_pwm/2.0 - t6 - t4)/2.0;
        double t7 = (T_pwm/2.0 - t6 - t4)/2.0;
        gsl_vector_set(T_on, 0, t0);
        gsl_vector_set(T_on, 4, t4);
        gsl_vector_set(T_on, 6, t6);
        gsl_vector_set(T_on, 7, t7);
    } else if(-2*M_PI/3 <= phi_ref && phi_ref < -M_PI/3) {
        // Sector 5
        double t4 = tau * cos(phi_ref-7*M_PI/6);
        double t5 = tau * cos(phi_ref-11*M_PI/6);
        double t0 = (T_pwm/2.0 - t4 - t5)/2.0;
        double t7 = (T_pwm/2.0 - t4 - t5)/2.0;
        gsl_vector_set(T_on, 0, t0);
        gsl_vector_set(T_on, 4, t4);
        gsl_vector_set(T_on, 5, t5);
        gsl_vector_set(T_on, 7, t7);
    } else if(-M_PI/3 <= phi_ref && phi_ref < 0) {
        // Sector 6
        double t5 = tau * cos(phi_ref-3*M_PI_2);
        double t1 = tau * cos(phi_ref-M_PI/6);
        double t0 = (T_pwm/2.0 - t5 - t1)/2.0;
        double t7 = (T_pwm/2.0 - t5 - t1)/2.0;
        gsl_vector_set(T_on, 0, t0);
        gsl_vector_set(T_on, 1, t1);
        gsl_vector_set(T_on, 5, t5);
        gsl_vector_set(T_on, 7, t7);
    } else {
        printf("ERROR: synthesize() failure: phi_ref out of range\n");
    }

    return;
}