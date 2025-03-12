#include "testbench.h"

void vectorMul(const size_t R, const double *v, const double a, double *result) {
    // This function performs the multiplication of vector v with the skalar a.
    for (size_t i = 0; i < R; i++) {
        result[i] = a*v[i];
    }
    return;
}

void vectorSum(const size_t R, const double *v, const double *w, double *result) {
    // This function performs the vector sum v+w.
    for (size_t i = 0; i < R; i++) {
        result[i] = v[i] + w[i];
    }
    return;
 }

void matrixMul(const size_t R1, const size_t C1, const size_t R2, const double A[R1][C1],
 const double v[R2], double result[R1]) {
    // This functions performs the matrix-vector multiplication A*v.
	if (C1 != R2) {
		printf("ERROR: #cols of matrix != #rows of vector\n");
		return;
	}

    for (size_t i = 0; i < R1; i++) {
		result[i] = 0;
		for (size_t j = 0; j < R2; j++) {
			result[i] += A[i][j] * v[j];
		}
	}

    return;
}

double norm2(const size_t R, const double *v) {
    // This function performs the euclidian norm ||v||.
    double result = 0;
    for (size_t i = 0; i < R; i++) {
        result += v[i]*v[i];
    }

    return sqrt(result);
}

/*
void compute_on_time_bench(double t_abc_arr[], const double v_dq0_arr[], const double theta_elec_rad) {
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
*/
void park_to_clarke_bench(double *v_alphabeta0, const double *v_dq0, const double theta_rad) {
    // This function implements the Park to Clark transform for an
    // a-phase to q-axis alignment. Theta is the electric angle.
    double transform[3][3] = {{ sin(theta_rad), cos(theta_rad), 0},
                              {-cos(theta_rad), sin(theta_rad), 0},
                              { 0,              0,              1}};
    matrixMul(3, 3, 3, transform, v_dq0, v_alphabeta0);
    return;
}

void synthesize_bench(double *t_abc, const double *v_alphabeta0, const double V_dc, const double T_pwm) {
    // This function calculates half the on-time for the phases a, b and c
    // based on a desired output voltage in the alpha-beta frame.
    double t_space_vec[8] = {0, 0, 0, 0, 0, 0, 0, 0};
    const double V_ref    = norm2(3, v_alphabeta0);
    const double phi_ref  = atan2(v_alphabeta0[1], v_alphabeta0[0]);
    const double tau      = sqrt(3) * V_ref/V_dc * T_pwm/2.0;
    
    if(0 <= phi_ref && phi_ref < M_PI/3) {
        // Sector 1
        t_space_vec[1] = tau * cos(phi_ref+M_PI/6);
        t_space_vec[3] = tau * cos(phi_ref-M_PI_2);
        t_space_vec[7] = (T_pwm/2.0 - t_space_vec[1] - t_space_vec[3])/2.0;
    } else if(M_PI/3 <= phi_ref && phi_ref < 2*M_PI/3) {
        // Sector 2
        t_space_vec[3] = tau * cos(phi_ref-M_PI/6);
        t_space_vec[2] = tau * cos(phi_ref-5*M_PI/6);
        t_space_vec[7] = (T_pwm/2.0 - t_space_vec[3] - t_space_vec[2])/2.0;
    } else if(2*M_PI/3 <= phi_ref && phi_ref < M_PI) {
        // Sector 3
        t_space_vec[2] = tau * cos(phi_ref-M_PI_2);
        t_space_vec[6] = tau * cos(phi_ref-7*M_PI/6);
        t_space_vec[7] = (T_pwm/2.0 - t_space_vec[2] - t_space_vec[6])/2.0;
    } else if(-M_PI <= phi_ref && phi_ref < -2*M_PI/3) {
        // Sector 4
        t_space_vec[6] = tau * cos(phi_ref-5*M_PI/6);
        t_space_vec[4] = tau * cos(phi_ref-3*M_PI_2);
        t_space_vec[7] = (T_pwm/2.0 - t_space_vec[6] - t_space_vec[4])/2.0;
    } else if(-2*M_PI/3 <= phi_ref && phi_ref < -M_PI/3) {
        // Sector 5
        t_space_vec[4] = tau * cos(phi_ref-7*M_PI/6);
        t_space_vec[5] = tau * cos(phi_ref-11*M_PI/6);
        t_space_vec[7] = (T_pwm/2.0 - t_space_vec[4] - t_space_vec[5])/2.0;
    } else if(-M_PI/3 <= phi_ref && phi_ref < 0) {
        // Sector 6
        t_space_vec[5] = tau * cos(phi_ref-3*M_PI_2);
        t_space_vec[1] = tau * cos(phi_ref-M_PI/6);
        t_space_vec[7] = (T_pwm/2.0 - t_space_vec[5] - t_space_vec[1])/2.0;
    } else {
        printf("ERROR: synthesize() failure: phi_ref out of range\n");
    }

    double space_vec_to_abc_transform[3][8] = {{0, 1, 0, 1, 0, 1, 0, 1},
                                               {0, 0, 1, 1, 0, 0, 1, 1},
                                               {0, 0, 0, 0, 1, 1, 1, 1}};
    matrixMul(3, 8, 8, space_vec_to_abc_transform, t_space_vec, t_abc);

    return;
}