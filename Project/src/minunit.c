#include <stdio.h>
#include "minunit.h"
#include "svpwm.h"
#include "testbench.h"

int tests_run = 0;

static char *test_matrixMul() {
    const double tol = 1e-4;
    int passed = 1;
    double A[2][2];
    double v[2];
    double ana_solution[2];
    double num_solution[2];
    
    // A = [1 0] ; v = [1] --> A*v = [1]
    //     [0 1]       [2]           [2]
    A[0][0] = 1; A[0][1] = 0;
    A[1][0] = 0; A[1][1] = 1;
    v[0] = 1;
    v[1] = 2;
    ana_solution[0] = 1;
    ana_solution[1] = 2;
    matrixMul(2, 2, 2, A, v, num_solution);
    for (size_t i = 0; i < 2; i++) {
        if (fabs(num_solution[i] - ana_solution[i]) > tol) {
           passed = 0;
        }
    }
    mu_assert("error: for A = I and v = {1, 2}, A*v != {1, 2}", passed);

    // A = [1.9 2.8] ; v = [5.5] --> A*v = [28.37]
    //     [3.7 4.6]       [6.4]           [49.79]
    A[0][0] = 1.9; A[0][1] = 2.8;
    A[1][0] = 3.7; A[1][1] = 4.6;
    v[0] = 5.5;
    v[1] = 6.4;
    ana_solution[0] = 28.37;
    ana_solution[1] = 49.79;
    matrixMul(2, 2, 2, A, v, num_solution);
    for (size_t i = 0; i < 2; i++) {
        if (fabs(num_solution[i] - ana_solution[i]) > tol) {
           passed = 0;
        }
    }
    mu_assert("error: for A = {{1.9, 2.8}, {3.7, 4.6}} and v = {5.5, 6.4}, A*v != {28.37, 49.79}", passed);

    return 0;
}

static char *test_norm2() {
    const double tol = 1e-4;
    double v[2];
    double ana_solution;
    double num_solution;
    
    // v = [1] --> ||v||_2 = 2.24
    //     [2]
    v[0] = 1;
    v[1] = 2;
    ana_solution = 2.23607;
    num_solution = norm2(2, v);
    mu_assert("error: for v = {1, 2}, ||v||_2 != 2.24", fabs(num_solution - ana_solution) < tol);

    // v = [ 5.53] --> ||v||_2 = sqrt(5)
    //     [-8.62]
    v[0] =  5.53;
    v[1] = -8.62;
    ana_solution = 10.24136;
    num_solution = norm2(2, v);
    mu_assert("error: for v = {5.53, -8.62}, ||v||_2 != 10.24", fabs(num_solution - ana_solution) < tol);

    return 0;
}

static char *test_park_to_clarke() {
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
    park_to_clarke(num_solution, v_dq0, theta_elec);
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
    park_to_clarke(num_solution, v_dq0, theta_elec);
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
    park_to_clarke(num_solution, v_dq0, theta_elec);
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

static char *test_park_to_clarke_bench() {
    const double tol = 1e-04;
    double v_dq0[3];
    double ana_solution[3];
    double num_solution[3];
    double diff[3];
    double theta_elec;
    
    // SMOKE TESTS:
    // v_dq0 = [0, 1, 0], theta = 0 --> v_alphabeta0 = [1, 0, 0]
    // Set input:
    v_dq0[0] = 0;
    v_dq0[1] = 1;
    v_dq0[2] = 0;
    theta_elec = 0;
    // Set analytical solution:
    ana_solution[0] = 1;
    ana_solution[1] = 0;
    ana_solution[2] = 0;
    // Calculate numerical solution:
    park_to_clarke_bench(num_solution, v_dq0, theta_elec);
    // Calculate diff to expected result (abs. error):
    vectorMul(3, ana_solution, -1, ana_solution);
    vectorSum(3, num_solution, ana_solution, diff);
    // Check if error is within tolerance;
    mu_assert("error: for v_dq0 = [0, 1, 0] and theta = 0, v_alphabeta0 != [1, 0, 0]", norm2(3, diff) < tol);
    // v_dq0 = [1, 0, 0], theta = pi/2 --> v_alphabeta0 = [1, 0, 0]
    // Set input:
    v_dq0[0] = 1;
    v_dq0[1] = 0;
    v_dq0[2] = 0;
    theta_elec = M_PI_2;
    // Set analytical solution:
    ana_solution[0] = 1;
    ana_solution[1] = 0;
    ana_solution[2] = 0;
    // Calculate numerical solution:
    park_to_clarke_bench(num_solution, v_dq0, theta_elec);
    // Calculate diff to expected result (abs. error):
    vectorMul(3, ana_solution, -1, ana_solution);
    vectorSum(3, num_solution, ana_solution, diff);
    // Check if error is within tolerance;
    mu_assert("error: for v_dq0 = [1, 0, 0] and theta = 0, v_alphabeta0 != [1, 0, 0]", norm2(3, diff) < tol);
    
    // RANDOM TEST:
    // v_dq0 = [92.3880, -32.2683, 0], theta = pi/8 --> v_alphabeta0 = [5.5433, -97.7039, 0]
    // Set input:
    v_dq0[0] =  92.3880;
    v_dq0[1] = -32.2683;
    v_dq0[2] =   0;
    theta_elec = M_PI/8;
    // Set analytical solution:
    ana_solution[0] =   5.5433;
    ana_solution[1] = -97.7039;
    ana_solution[2] =   0;
    // Calculate numerical solution:
    park_to_clarke_bench(num_solution, v_dq0, theta_elec);
    // Calculate diff to expected result (abs. error):
    vectorMul(3, ana_solution, -1, ana_solution);
    vectorSum(3, num_solution, ana_solution, diff);
    // Check if error is within tolerance;
    mu_assert("error: for v_dq0 = [92.3880, -32.2683, 0] and theta = pi/8, v_alphabeta0 != [5.5433, -97.7039, 0]", norm2(3, diff) < tol);
    
    return 0;
}

static char *test_synthesize() {
    double tol   = 1e-6;
    double V_dc  = 400*sqrt(2);
    double T_pwm = 100e-6;
    gsl_vector *v_alphabeta0 = gsl_vector_alloc(3);
    gsl_vector *ana_solution = gsl_vector_alloc(3);
    gsl_vector *num_solution = gsl_vector_alloc(3);
    gsl_vector *diff         = gsl_vector_alloc(3);

    // SMOKE TESTS:
    // v_alphabeta0 = [2/3*V_dc, 0, 0] --> t_space_vec = [0, 5e-5, 0, 0, 0, 0, 0, 0] --> t_abc = [5e-5, 0, 0]
    // Set input:
    gsl_vector_set(v_alphabeta0, 0, 2.0/3*V_dc);
    gsl_vector_set(v_alphabeta0, 1, 0);
    gsl_vector_set(v_alphabeta0, 2, 0);
    // Set analytical solution:
    gsl_vector_set(ana_solution, 0, 5e-5 + 0 + 0);
    gsl_vector_set(ana_solution, 1, 0 + 0);
    gsl_vector_set(ana_solution, 2, 0);
    // Calculate numerical solution:
    synthesize(num_solution, v_alphabeta0, V_dc, T_pwm);
    // Calculate diff to expected result (abs. error):
    gsl_vector_memcpy(diff, num_solution);
    gsl_vector_sub(diff, ana_solution);
    // Check if error is within tolerance;
    mu_assert("error: for v_alphabeta0 = [2/3*V_dc, 0, 0], t_abc != [5e-5, 0, 0]", gsl_blas_dnrm2(diff) < tol);

    // v_alphabeta0 = 2/3*V_dc*cos(30deg) < 30deg --> t_space_vec = [0, 2.5e-5, 0, 2.5e-5, 0, 0, 0, 0] --> t_abc = [5e-5, 2.5e-5, 0]
    // Set input:
    gsl_vector_set(v_alphabeta0, 0, 0.5*V_dc);
    gsl_vector_set(v_alphabeta0, 1, sqrt(3)/6*V_dc);
    gsl_vector_set(v_alphabeta0, 2, 0);
    // Set analytical solution:
    gsl_vector_set(ana_solution, 0, 2.5e-5 + 2.5e-5 + 0);
    gsl_vector_set(ana_solution, 1, 2.5e-5 + 0);
    gsl_vector_set(ana_solution, 2, 0);
    // Calculate numerical solution:
    synthesize(num_solution, v_alphabeta0, V_dc, T_pwm);
    // Calculate diff to expected result (abs. error):
    gsl_vector_memcpy(diff, num_solution);
    gsl_vector_sub(diff, ana_solution);
    // Check if error is within tolerance;
    mu_assert("error: for v_alphabeta0 = 2/3*V_dc*cos(30deg) < 30deg, t_abc = [5e-5, 2.5e-5, 0]", gsl_blas_dnrm2(diff) < tol);

    // RANDOM TEST:
    // v_alphabeta0 = 150 < 220deg --> t_space_vec = [1.37e-5, 0, 0, 0, 1.48e-5, 0, 7.85e-6, 1.37e-5] --> t_abc = [1.37e-5, 2.16e-5, 3.64e-5]
    // Set input:
    gsl_vector_set(v_alphabeta0, 0, -150*cos(2*M_PI/9));
    gsl_vector_set(v_alphabeta0, 1, -150*sin(2*M_PI/9));
    gsl_vector_set(v_alphabeta0, 2, 0);
    // Set analytical solution:
    gsl_vector_set(ana_solution, 0, 1.37e-5);
    gsl_vector_set(ana_solution, 1, 7.85e-6 + 1.37e-5);
    gsl_vector_set(ana_solution, 2, 7.85e-6 + 1.48e-5 + 1.37e-5);
    // Calculate numerical solution:
    synthesize(num_solution, v_alphabeta0, V_dc, T_pwm);
    // Calculate diff to expected result (abs. error):
    gsl_vector_memcpy(diff, num_solution);
    gsl_vector_sub(diff, ana_solution);
    // Check if error is within tolerance;
    mu_assert("error: for v_alphabeta0 = 150 < 220deg --> t_abc = [1.37e-5, 2.16e-5, 3.64e-5]", gsl_blas_dnrm2(diff) < tol);

    // Free memory:
    gsl_vector_free(v_alphabeta0);
    gsl_vector_free(ana_solution);
    gsl_vector_free(num_solution);
    gsl_vector_free(diff);

    return 0;
}

static char *test_synthesize_bench() {
    double tol   = 1e-6;
    double V_dc  = 400*sqrt(2);
    double T_pwm = 100e-6;
    double v_alphabeta0[3];
    double ana_solution[3];
    double num_solution[3];
    double diff[3];

    // SMOKE TESTS:
    // v_alphabeta0 = [2/3*V_dc, 0, 0] --> t_space_vec = [0, 5e-5, 0, 0, 0, 0, 0, 0] --> t_abc = [5e-5, 0, 0]
    // Set input:
    v_alphabeta0[0] = 2.0/3*V_dc;
    v_alphabeta0[1] = 0;
    v_alphabeta0[2] = 0;
    // Set analytical solution:
    ana_solution[0] = 5e-5 + 0 + 0;
    ana_solution[1] = 0 + 0;
    ana_solution[2] = 0;
    // Calculate numerical solution:
    synthesize_bench(num_solution, v_alphabeta0, V_dc, T_pwm);
    // Calculate diff to expected result (abs. error):
    vectorMul(3, ana_solution, -1, ana_solution);
    vectorSum(3, num_solution, ana_solution, diff);
    // Check if error is within tolerance;
    mu_assert("error: for v_alphabeta0 = [2/3*V_dc, 0, 0], t_abc != [5e-5, 0, 0]", norm2(3, diff) < tol);

    // v_alphabeta0 = 2/3*V_dc*cos(30deg) < 30deg --> t_space_vec = [0, 2.5e-5, 0, 2.5e-5, 0, 0, 0, 0] --> t_abc = [5e-5, 2.5e-5, 0]
    // Set input:
    v_alphabeta0[0] = 0.5*V_dc;
    v_alphabeta0[1] = sqrt(3)/6*V_dc;
    v_alphabeta0[2] = 0;
    // Set analytical solution:
    ana_solution[0] = 2.5e-5 + 2.5e-5 + 0;
    ana_solution[1] = 2.5e-5 + 0;
    ana_solution[2] = 0;
    // Calculate numerical solution:
    synthesize_bench(num_solution, v_alphabeta0, V_dc, T_pwm);
    // Calculate diff to expected result (abs. error):
    vectorMul(3, ana_solution, -1, ana_solution);
    vectorSum(3, num_solution, ana_solution, diff);
    // Check if error is within tolerance;
    mu_assert("error: for v_alphabeta0 = 2/3*V_dc*cos(30deg) < 30deg, t_abc != [5e-5, 2.5e-5, 0]", norm2(3, diff) < tol);

    // RANDOM TEST:
    // v_alphabeta0 = 150 < 220deg --> t_space_vec = [1.37e-5, 0, 0, 0, 1.48e-5, 0, 7.85e-6, 1.37e-5] --> t_abc = [1.37e-5, 2.16e-5, 3.64e-5]
    // Set input:
    v_alphabeta0[0] = -150*cos(2*M_PI/9);
    v_alphabeta0[1] = -150*sin(2*M_PI/9);
    v_alphabeta0[2] = 0;
    // Set analytical solution:
    ana_solution[0] = 1.37e-5;
    ana_solution[1] = 7.85e-6 + 1.37e-5;
    ana_solution[2] = 7.85e-6 + 1.48e-5 + 1.37e-5;
    // Calculate numerical solution:
    synthesize_bench(num_solution, v_alphabeta0, V_dc, T_pwm);
    // Calculate diff to expected result (abs. error):
    vectorMul(3, ana_solution, -1, ana_solution);
    vectorSum(3, num_solution, ana_solution, diff);
    // Check if error is within tolerance;
    mu_assert("error: for v_alphabeta0 = 150 < 220deg --> t_abc != [1.37e-5, 2.16e-5, 3.64e-5]", norm2(3, diff) < tol);

    return 0;
}

// Add tests to run below:
static char* all_tests() {
    //mu_run_test(test_matrixMul); --> Redefine function as non-static to run tests
    //mu_run_test(test_norm2); --> Redefine function as non-static to run tests
    mu_run_test(test_park_to_clarke);
    //mu_run_test(test_park_to_clarke_bench); --> Redefine function as non-static to run tests
    mu_run_test(test_synthesize);
    //mu_run_test(test_synthesize_bench); --> Redefine function as non-static to run tests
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