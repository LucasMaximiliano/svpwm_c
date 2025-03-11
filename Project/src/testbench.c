#include "testbench.h"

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
    double result = 0;
    for (size_t i = 0; i < R; i++) {
        result += v[i]*v[i];
    }

    return sqrt(result);
}

/*
void compute_on_time(double t_abc_arr[], const double v_dq0_arr[], const double theta_elec_rad) {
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
void park_to_clarke(gsl_vector *v_alphabeta0, const gsl_vector *v_dq0, const double theta_rad) {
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

void synthesize(gsl_vector *t_abc, const gsl_vector *v_alphabeta0, const double V_dc, const double T_pwm) {
    // This function calculates half the on-time for the phases a, b and c
    // based on a desired output voltage in the alpha-beta frame.
    gsl_vector *t_space_vec = gsl_vector_alloc(3);
    const double V_ref      = gsl_blas_dnrm2(v_alphabeta0);
    const double phi_ref    = atan2(gsl_vector_get(v_alphabeta0, 1), gsl_vector_get(v_alphabeta0, 0));
    const double tau        = sqrt(3) * V_ref/V_dc * T_pwm/2;
    
    gsl_vector_set_zero(t_abc);
    
    if(0 <= phi_ref && phi_ref < M_PI/3) {
        // Sector 1
        //    cba
        // t1 001   t_a = t1 + t3 + t7           [1 1 1] [t1]
        // t3 011   t_b =      t3 + t7   t_abc = [0 1 1]*[t3]
        // t7 111   t_c =           t7           [0 0 1] [t7]
        // Analogous for all other sectors
        double t1 = tau * cos(phi_ref+M_PI/6);
        double t3 = tau * cos(phi_ref-M_PI_2);
        double t7 = (T_pwm/2.0 - t1 - t3)/2.0;
        gsl_vector_set(t_space_vec, 0, t1);
        gsl_vector_set(t_space_vec, 1, t3);
        gsl_vector_set(t_space_vec, 2, t7);
        double space_vec_to_abc_entries[] = {
            1, 1, 1,
            0, 1, 1,
            0, 0, 1
        };
        const gsl_matrix_view space_vec_to_abc_view = gsl_matrix_view_array(space_vec_to_abc_entries, 3, 3);
        const gsl_matrix *space_vec_to_abc = &space_vec_to_abc_view.matrix;
        gsl_blas_dgemv(CblasNoTrans, 1, space_vec_to_abc, t_space_vec, 0, t_abc);
    } else if(M_PI/3 <= phi_ref && phi_ref < 2*M_PI/3) {
        // Sector 2
        double t3 = tau * cos(phi_ref-M_PI/6);
        double t2 = tau * cos(phi_ref-5*M_PI/6);
        double t7 = (T_pwm/2.0 - t3 - t2)/2.0;
        gsl_vector_set(t_space_vec, 0, t3);
        gsl_vector_set(t_space_vec, 1, t2);
        gsl_vector_set(t_space_vec, 2, t7);
        double space_vec_to_abc_entries[] = {
            1, 0, 1,
            1, 1, 1,
            0, 0, 1
        };
        const gsl_matrix_view space_vec_to_abc_view = gsl_matrix_view_array(space_vec_to_abc_entries, 3, 3);
        const gsl_matrix *space_vec_to_abc = &space_vec_to_abc_view.matrix;
        gsl_blas_dgemv(CblasNoTrans, 1, space_vec_to_abc, t_space_vec, 0, t_abc);
    } else if(2*M_PI/3 <= phi_ref && phi_ref < M_PI) {
        // Sector 3
        double t2 = tau * cos(phi_ref-M_PI_2);
        double t6 = tau * cos(phi_ref-7*M_PI/6);
        double t7 = (T_pwm/2.0 - t2 - t6)/2.0;
        gsl_vector_set(t_space_vec, 0, t2);
        gsl_vector_set(t_space_vec, 1, t6);
        gsl_vector_set(t_space_vec, 2, t7);
        double space_vec_to_abc_entries[] = {
            0, 0, 1,
            1, 1, 1,
            0, 1, 1
        };
        const gsl_matrix_view space_vec_to_abc_view = gsl_matrix_view_array(space_vec_to_abc_entries, 3, 3);
        const gsl_matrix *space_vec_to_abc = &space_vec_to_abc_view.matrix;
        gsl_blas_dgemv(CblasNoTrans, 1, space_vec_to_abc, t_space_vec, 0, t_abc);
    } else if(-M_PI <= phi_ref && phi_ref < -2*M_PI/3) {
        // Sector 4
        double t6 = tau * cos(phi_ref-5*M_PI/6);
        double t4 = tau * cos(phi_ref-3*M_PI_2);
        double t7 = (T_pwm/2.0 - t6 - t4)/2.0;
        gsl_vector_set(t_space_vec, 0, t6);
        gsl_vector_set(t_space_vec, 1, t4);
        gsl_vector_set(t_space_vec, 2, t7);
        double space_vec_to_abc_entries[] = {
            0, 0, 1,
            1, 0, 1,
            1, 1, 1
        };
        const gsl_matrix_view space_vec_to_abc_view = gsl_matrix_view_array(space_vec_to_abc_entries, 3, 3);
        const gsl_matrix *space_vec_to_abc = &space_vec_to_abc_view.matrix;
        gsl_blas_dgemv(CblasNoTrans, 1, space_vec_to_abc, t_space_vec, 0, t_abc);
    } else if(-2*M_PI/3 <= phi_ref && phi_ref < -M_PI/3) {
        // Sector 5
        double t4 = tau * cos(phi_ref-7*M_PI/6);
        double t5 = tau * cos(phi_ref-11*M_PI/6);
        double t7 = (T_pwm/2.0 - t4 - t5)/2.0;
        gsl_vector_set(t_space_vec, 0, t4);
        gsl_vector_set(t_space_vec, 1, t5);
        gsl_vector_set(t_space_vec, 2, t7);
        double space_vec_to_abc_entries[] = {
            0, 1, 1,
            0, 0, 1,
            1, 1, 1
        };
        const gsl_matrix_view space_vec_to_abc_view = gsl_matrix_view_array(space_vec_to_abc_entries, 3, 3);
        const gsl_matrix *space_vec_to_abc = &space_vec_to_abc_view.matrix;
        gsl_blas_dgemv(CblasNoTrans, 1, space_vec_to_abc, t_space_vec, 0, t_abc);
    } else if(-M_PI/3 <= phi_ref && phi_ref < 0) {
        // Sector 6
        double t5 = tau * cos(phi_ref-3*M_PI_2);
        double t1 = tau * cos(phi_ref-M_PI/6);
        double t7 = (T_pwm/2.0 - t5 - t1)/2.0;
        gsl_vector_set(t_space_vec, 0, t5);
        gsl_vector_set(t_space_vec, 1, t1);
        gsl_vector_set(t_space_vec, 2, t7);
        double space_vec_to_abc_entries[] = {
            1, 1, 1,
            0, 0, 1,
            1, 0, 1
        };
        const gsl_matrix_view space_vec_to_abc_view = gsl_matrix_view_array(space_vec_to_abc_entries, 3, 3);
        const gsl_matrix *space_vec_to_abc = &space_vec_to_abc_view.matrix;
        gsl_blas_dgemv(CblasNoTrans, 1, space_vec_to_abc, t_space_vec, 0, t_abc);
    } else {
        printf("ERROR: synthesize() failure: phi_ref out of range\n");
    }

    return;
}
*/