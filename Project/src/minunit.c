#include <stdio.h>
#include "minunit.h"
#include "svpwm.h"

int tests_run = 0;

static char *test_inverse_park() {
    /* RANDOM TEST:
     * v_a   = 100sin(0)
     * v_b   = 100sin(0-2pi/3)
     * v_c   = 100sin(0+2pi/3)
     * theta = pi/8
     */
    // Define variables:
    const double tol        = 1e-04;
    const double theta_elec = M_PI/8;
    gsl_vector *v_abc = gsl_vector_alloc(3);
    double v_abc_expec_entries[] = {
        0,
        -86.6025,
        86.6025
    };
    gsl_vector_view v_abc_expec_view = gsl_vector_view_array(v_abc_expec_entries, 3);
    gsl_vector *v_abc_expec = &v_abc_expec_view.vector;
    double v_dq0_entries[] = {
        92.38795325,
        -38.26834324,
        0
    };
    gsl_vector_view v_dq0_view = gsl_vector_view_array(v_dq0_entries, 3);
    gsl_vector *v_dq0 = &v_dq0_view.vector;
    
    // Evaluate function to test:
    inverse_park(v_abc, v_dq0, theta_elec);
    
    // Calculate diff to expected result (absolute error):
    gsl_vector *diff  = gsl_vector_alloc(3);
    gsl_vector_memcpy(diff, v_abc);
    gsl_vector_sub(diff, v_abc_expec);
    
    // Assert test:
    mu_assert("error: for v_dq0 = [92.3880, -38.2683, 0], v_abc != [0, -86.6025, 86.6025]", gsl_blas_dnrm2(diff) < tol);
    
    // Free memory:
    gsl_vector_free(v_abc);
    gsl_vector_free(diff);

    return 0;
}

static char *test_park_to_clark() {
    const double tol         = 1e-04;
    gsl_vector *v_dq0        = gsl_vector_alloc(3);
    gsl_vector *ana_solution = gsl_vector_alloc(3);
    gsl_vector *num_solution = gsl_vector_alloc(3);
    gsl_vector *diff         = gsl_vector_alloc(3);
    double theta_elec;
    
    // SMOKE TESTS:
    // v_dq0 = [0, 1, 0], theta = 0 --> v_alphabeta0 = [1, 0, 0]
    // Set input:
    gsl_vector_set(v_dq0, 0, 0);
    gsl_vector_set(v_dq0, 1, 1);
    gsl_vector_set(v_dq0, 2, 0);
    theta_elec = 0;
    // Set analytical solution:
    gsl_vector_set(ana_solution, 0, 1);
    gsl_vector_set(ana_solution, 1, 0);
    gsl_vector_set(ana_solution, 2, 0);
    // Calculate numerical solution:
    park_to_clark(num_solution, v_dq0, theta_elec);
    // Calculate diff to expected result (abs. error):
    gsl_vector_memcpy(diff, num_solution);
    gsl_vector_sub(diff, ana_solution);
    // Check if error is within tolerance;
    mu_assert("error: for v_dq0 = [0, 1, 0] and theta = 0, v_alphabeta0 != [1, 0, 0]", gsl_blas_dnrm2(diff) < tol);
    // v_dq0 = [1, 0, 0], theta = pi/2 --> v_alphabeta0 = [1, 0, 0]
    // Set input:
    gsl_vector_set(v_dq0, 0, 1);
    gsl_vector_set(v_dq0, 1, 0);
    gsl_vector_set(v_dq0, 2, 0);
    theta_elec = M_PI_2;
    // Set analytical solution:
    gsl_vector_set(ana_solution, 0, 1);
    gsl_vector_set(ana_solution, 1, 0);
    gsl_vector_set(ana_solution, 2, 0);
    // Calculate numerical solution:
    park_to_clark(num_solution, v_dq0, theta_elec);
    // Calculate diff to expected result (abs. error):
    gsl_vector_memcpy(diff, num_solution);
    gsl_vector_sub(diff, ana_solution);
    // Check if error is within tolerance;
    mu_assert("error: for v_dq0 = [1, 0, 0] and theta = 0, v_alphabeta0 != [1, 0, 0]", gsl_blas_dnrm2(diff) < tol);
    
    // RANDOM TEST:
    // v_dq0 = [92.3880, -32.2683, 0], theta = pi/8 --> v_alphabeta0 = [5.5433, -97.7039, 0]
    // Set input:
    gsl_vector_set(v_dq0, 0,  92.3880);
    gsl_vector_set(v_dq0, 1, -32.2683);
    gsl_vector_set(v_dq0, 2,   0);
    theta_elec = M_PI/8;
    // Set analytical solution:
    gsl_vector_set(ana_solution, 0,   5.5433);
    gsl_vector_set(ana_solution, 1, -97.7039);
    gsl_vector_set(ana_solution, 2,   0);
    // Calculate numerical solution:
    park_to_clark(num_solution, v_dq0, theta_elec);
    // Calculate diff to expected result (abs. error):
    gsl_vector_memcpy(diff, num_solution);
    gsl_vector_sub(diff, ana_solution);
    // Check if error is within tolerance;
    mu_assert("error: for v_dq0 = [92.3880, -32.2683, 0] and theta = pi/8, v_alphabeta0 != [5.5433, -97.7039, 0]", gsl_blas_dnrm2(diff) < tol);

    // Free memory:
    gsl_vector_free(v_dq0);
    gsl_vector_free(ana_solution);
    gsl_vector_free(num_solution);
    gsl_vector_free(diff);

    return 0;
}

static char *test_vector_projection() {
    double tol = 1e-04;
    gsl_vector *proj   = gsl_vector_alloc(2);
    gsl_vector *proj_x = gsl_vector_alloc(2);
    gsl_vector *proj_y = gsl_vector_alloc(2);
    gsl_vector *test   = gsl_vector_alloc(2);
    gsl_vector *diff   = gsl_vector_alloc(2);
    gsl_vector *e_x    = gsl_vector_alloc(2);
    gsl_vector *e_y    = gsl_vector_alloc(2);
    gsl_vector_set_basis(e_x, 0);
    gsl_vector_set_basis(e_y, 1);

    // SMOKE TESTS:
    // [1, 1]
    gsl_vector_set(test, 0, 1);
    gsl_vector_set(test, 1, 1);
    gsl_vector_memcpy(proj_x, e_x);
    gsl_vector_memcpy(proj_y, e_y);
    vector_projection(proj, test, e_x);
    gsl_vector_memcpy(diff, proj);
    gsl_vector_sub(diff, proj_x);
    mu_assert("error: for [1, 1], proj_x != [1, 0]", gsl_blas_dnrm2(diff) < tol);
    vector_projection(proj, test, e_y);
    gsl_vector_memcpy(diff, proj);
    gsl_vector_sub(diff, proj_y);
    mu_assert("error: for [1, 1], proj_y != [0, 1]", gsl_blas_dnrm2(diff) < tol);
    // [0, 1]
    gsl_vector_set(test, 0, 0);
    gsl_vector_set(test, 1, 1);
    gsl_vector_set_zero(proj_x);
    gsl_vector_memcpy(proj_y, e_y);
    vector_projection(proj, test, e_x);
    gsl_vector_memcpy(diff, proj);
    gsl_vector_sub(diff, proj_x);
    mu_assert("error: for [0, 1], proj_x != [0, 0]", gsl_blas_dnrm2(diff) < tol);
    vector_projection(proj, test, e_y);
    gsl_vector_memcpy(diff, proj);
    gsl_vector_sub(diff, proj_y);
    mu_assert("error: for [0, 1], proj_y != [0, 1]", gsl_blas_dnrm2(diff) < tol);
    // [1, 0]
    gsl_vector_set(test, 0, 1);
    gsl_vector_set(test, 1, 0);
    gsl_vector_memcpy(proj_x, e_x);
    gsl_vector_set_zero(proj_y);
    vector_projection(proj, test, e_x);
    gsl_vector_memcpy(diff, proj);
    gsl_vector_sub(diff, proj_x);
    mu_assert("error: for [1, 0], proj_x != [1, 0]", gsl_blas_dnrm2(diff) < tol);
    vector_projection(proj, test, e_y);
    gsl_vector_memcpy(diff, proj);
    gsl_vector_sub(diff, proj_y);
    mu_assert("error: for [1, 0], proj_y != [0, 0]", gsl_blas_dnrm2(diff) < tol);

    // RANDOM TEST:
    // Calculate projection of [-0.3307, 0.4004] to [0.4598, −0.9363]. Special use
    // here: proj_x = [0.4598, −0.9363] and proj_y to store the analytic result.
    gsl_vector_set(test, 0, -0.3307);
    gsl_vector_set(test, 1,  0.4004);
    gsl_vector_set(proj_x, 0,  0.4598);
    gsl_vector_set(proj_x, 1, -0.9363);
    gsl_vector_set(proj_y, 0, -0.2227);
    gsl_vector_set(proj_y, 1,  0.4534);
    vector_projection(proj, test, proj_x);
    gsl_vector_memcpy(diff, proj);
    gsl_vector_sub(diff, proj_y);
    mu_assert("error: for [-0.3307, 0.4004], proj != [-0.2227, 0.4534]", gsl_blas_dnrm2(diff) < tol);

    // Free memory:
    gsl_vector_free(proj);
    gsl_vector_free(proj_x);
    gsl_vector_free(proj_y);
    gsl_vector_free(test);
    gsl_vector_free(diff);
    gsl_vector_free(e_x);
    gsl_vector_free(e_y);

    return 0;
}

static char *test_space_vector() {
    double tol = 1e-04;
    gsl_vector *v_abc        = gsl_vector_alloc(3);
    gsl_vector *ana_solution = gsl_vector_alloc(2);
    gsl_vector *num_solution = gsl_vector_alloc(2);
    gsl_vector *diff         = gsl_vector_alloc(2);

    // SMOKE TESTS:
    // v_abc = [1, 0, 0] --> space_vector = [1, 0]
    // Set input:
    gsl_vector_set(v_abc, 0, 1);
    gsl_vector_set(v_abc, 1, 0);
    gsl_vector_set(v_abc, 2, 0);
    // Set analytical solution:
    gsl_vector_set(ana_solution, 0, 1);
    gsl_vector_set(ana_solution, 1, 0);
    // Calculate numerical solution:
    space_vector(num_solution, v_abc);
    // Calculate diff to expected result (abs. error):
    gsl_vector_memcpy(diff, num_solution);
    gsl_vector_sub(diff, ana_solution);
    // Check if error is within tolerance;
    mu_assert("error: for v_abc = [1, 0, 0], space_vector != [1, 0]", gsl_blas_dnrm2(diff) < tol);

    // v_abc = [0, 1, 0] --> space_vector = [-0.5, -sqrt(3)/2]
    // Set input:
    gsl_vector_set(v_abc, 0, 0);
    gsl_vector_set(v_abc, 1, 1);
    gsl_vector_set(v_abc, 2, 0);
    // Set analytical solution:
    gsl_vector_set(ana_solution, 0, -0.5);
    gsl_vector_set(ana_solution, 1, -sqrt(3)/2);
    // Calculate numerical solution:
    space_vector(num_solution, v_abc);
    // Calculate diff to expected result (abs. error):
    gsl_vector_memcpy(diff, num_solution);
    gsl_vector_sub(diff, ana_solution);
    // Check if error is within tolerance;
    mu_assert("error: for v_abc = [0, 1, 0], space_vector != [-0.5, sqrt(3)/2]", gsl_blas_dnrm2(diff) < tol);
    
    // v_abc = [0, 0, 1] --> space_vector = [-0.5, sqrt(3)/2]
    // Set input:
    gsl_vector_set(v_abc, 0, 0);
    gsl_vector_set(v_abc, 1, 0);
    gsl_vector_set(v_abc, 2, 1);
    // Set analytical solution:
    gsl_vector_set(ana_solution, 0, -0.5);
    gsl_vector_set(ana_solution, 1, sqrt(3)/2);
    // Calculate numerical solution:
    space_vector(num_solution, v_abc);
    // Calculate diff to expected result (abs. error):
    gsl_vector_memcpy(diff, num_solution);
    gsl_vector_sub(diff, ana_solution);
    // Check if error is within tolerance;
    mu_assert("error: for v_abc = [0, 0, 1], space_vector != [-0.5, sqrt(3)/2]", gsl_blas_dnrm2(diff) < tol);

    // RANDOM TESTS:
    // v_abc = [0.0918, 0.7266, -0.9539] --> space_vector = [0.2055, -1.4554]
    // Set input:
    gsl_vector_set(v_abc, 0,  0.0918);
    gsl_vector_set(v_abc, 1,  0.7266);
    gsl_vector_set(v_abc, 2, -0.9539);
    // Set analytical solution:
    gsl_vector_set(ana_solution, 0,  0.2055);
    gsl_vector_set(ana_solution, 1, -1.4554);
    // Calculate numerical solution:
    space_vector(num_solution, v_abc);
    // Calculate diff to expected result (abs. error):
    gsl_vector_memcpy(diff, num_solution);
    gsl_vector_sub(diff, ana_solution);
    // Check if error is within tolerance;
    mu_assert("error: for v_abc = [0.0918, 0.7266, -0.9539], space_vector != [0.2055, -1.4554]", gsl_blas_dnrm2(diff) < tol);

    // v_abc = [-0.9921, 0.1909, -0.7236] --> space_vector = [-0.7258, -0.7920]
    // Set input:
    gsl_vector_set(v_abc, 0, -0.9921);
    gsl_vector_set(v_abc, 1,  0.1909);
    gsl_vector_set(v_abc, 2, -0.7236);
    // Set analytical solution:
    gsl_vector_set(ana_solution, 0, -0.7258);
    gsl_vector_set(ana_solution, 1, -0.7920);
    // Calculate numerical solution:
    space_vector(num_solution, v_abc);
    // Calculate diff to expected result (abs. error):
    gsl_vector_memcpy(diff, num_solution);
    gsl_vector_sub(diff, ana_solution);
    // Check if error is within tolerance;
    mu_assert("error: for v_abc = [-0.9921, 0.1909, -0.7236], space_vector != [-0.7258, -0.7920]", gsl_blas_dnrm2(diff) < tol);

    // Free memory:
    gsl_vector_free(v_abc);
    gsl_vector_free(ana_solution);
    gsl_vector_free(num_solution);
    gsl_vector_free(diff);

    return 0;
}

static char *test_synthesize() {
    double tol   = 1e-6;
    double V_dc  = 400*sqrt(2);
    double T_pwm = 100e-6;
    gsl_vector *v_alphabeta0 = gsl_vector_alloc(3);
    gsl_vector *ana_solution = gsl_vector_alloc(8);
    gsl_vector *num_solution = gsl_vector_alloc(8);
    gsl_vector *diff         = gsl_vector_alloc(8);

    // SMOKE TESTS:
    // v_alphabeta0 = [V_dc, 0, 0] --> T_on = [6.25e-6, 3.75e-5, 0, 0, 0, 0, 0, 6.25e-6]
    // Set input:
    gsl_vector_set(v_alphabeta0, 0, V_dc);
    gsl_vector_set(v_alphabeta0, 1, 0);
    gsl_vector_set(v_alphabeta0, 2, 0);
    // Set analytical solution:
    gsl_vector_set(ana_solution, 0, 6.25e-6);
    gsl_vector_set(ana_solution, 1, 3.75e-5);
    gsl_vector_set(ana_solution, 2, 0);
    gsl_vector_set(ana_solution, 3, 0);
    gsl_vector_set(ana_solution, 4, 0);
    gsl_vector_set(ana_solution, 5, 0);
    gsl_vector_set(ana_solution, 6, 0);
    gsl_vector_set(ana_solution, 7, 6.25e-6);
    // Calculate numerical solution:
    synthesize(num_solution, v_alphabeta0, V_dc, T_pwm);
    // Calculate diff to expected result (abs. error):
    gsl_vector_memcpy(diff, num_solution);
    gsl_vector_sub(diff, ana_solution);
    // Check if error is within tolerance;
    mu_assert("error: for v_alphabeta0 = [V_dc, 0, 0], T_on != [6.25e-6, 3.75e-5, 0, 0, 0, 0, 0, 6.25e-6]", gsl_blas_dnrm2(diff) < tol);

    // v_alphabeta0 = 2/3*V_dc*cos(30deg) < 30deg --> T_on = [1.25e-5, 1.25e-5, 0, 1.25e-5, 0, 0, 0, 1.25e-5]
    // Set input:
    gsl_vector_set(v_alphabeta0, 0, 0.5*V_dc);
    gsl_vector_set(v_alphabeta0, 1, sqrt(3)/6*V_dc);
    gsl_vector_set(v_alphabeta0, 2, 0);
    // Set analytical solution:
    gsl_vector_set(ana_solution, 0, 1.25e-5);
    gsl_vector_set(ana_solution, 1, 1.25e-5);
    gsl_vector_set(ana_solution, 2, 0);
    gsl_vector_set(ana_solution, 3, 1.25e-5);
    gsl_vector_set(ana_solution, 4, 0);
    gsl_vector_set(ana_solution, 5, 0);
    gsl_vector_set(ana_solution, 6, 0);
    gsl_vector_set(ana_solution, 7, 1.25e-5);
    // Calculate numerical solution:
    synthesize(num_solution, v_alphabeta0, V_dc, T_pwm);
    // Calculate diff to expected result (abs. error):
    gsl_vector_memcpy(diff, num_solution);
    gsl_vector_sub(diff, ana_solution);
    // Check if error is within tolerance;
    mu_assert("error: for v_alphabeta0 = 2/3*V_dc*cos(30deg) < 30deg, T_on != [1.25e-5, 1.25e-5, 0, 1.25e-5, 0, 0, 0, 1.25e-5]", gsl_blas_dnrm2(diff) < tol);

    // RANDOM TEST:
    // v_alphabeta0 = 350 < 220deg --> T_on = [1.18e-5, 0, 0, 0, 1.72e-5, 0, 9.16e-6, 1.18e-5]
    // Set input:
    gsl_vector_set(v_alphabeta0, 0, -350*cos(2*M_PI/9));
    gsl_vector_set(v_alphabeta0, 1, -350*sin(2*M_PI/9));
    gsl_vector_set(v_alphabeta0, 2, 0);
    // Set analytical solution:
    gsl_vector_set(ana_solution, 0, 1.18e-5);
    gsl_vector_set(ana_solution, 1, 0);
    gsl_vector_set(ana_solution, 2, 0);
    gsl_vector_set(ana_solution, 3, 0);
    gsl_vector_set(ana_solution, 4, 1.72e-5);
    gsl_vector_set(ana_solution, 5, 0);
    gsl_vector_set(ana_solution, 6, 9.16e-6);
    gsl_vector_set(ana_solution, 7, 1.18e-5);
    // Calculate numerical solution:
    synthesize(num_solution, v_alphabeta0, V_dc, T_pwm);
    // Calculate diff to expected result (abs. error):
    gsl_vector_memcpy(diff, num_solution);
    gsl_vector_sub(diff, ana_solution);
    // Check if error is within tolerance;
    mu_assert("error: for v_alphabeta0 = 350 < 220deg --> T_on = [1.18e-5, 0, 0, 0, 1.72e-5, 0, 9.16e-6, 1.18e-5]", gsl_blas_dnrm2(diff) < tol);

    // Free memory:
    gsl_vector_free(v_alphabeta0);
    gsl_vector_free(ana_solution);
    gsl_vector_free(num_solution);
    gsl_vector_free(diff);

    return 0;
}

// Add tests to run below:
static char* all_tests() {
    mu_run_test(test_inverse_park);
    mu_run_test(test_park_to_clark);
    mu_run_test(test_vector_projection);
    mu_run_test(test_space_vector);
    mu_run_test(test_synthesize);
    return 0;
} 

int main()
{
    char *result = all_tests();
    if(result != 0) {
        printf("%s\n", result);
    } else {
        printf("ALL TESTS PASSED\n");
    }
    printf("Tests run: %d\n", tests_run);

    return result != 0;

    
}