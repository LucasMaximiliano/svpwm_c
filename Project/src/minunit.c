#include <stdio.h>
#include "minunit.h"
#include "svpwm.h"

int tests_run = 0;

static char *test_inverse_park() {
    /* RANDOM TEST CASE:
     * v_a   = 100sin(0)
     * v_b   = 100sin(0-2pi/3)
     * v_c   = 100sin(0+2pi/3)
     * theta = pi/8
     */
    // Define variables:
    double tol        = 1e-04;
    double theta_elec = M_PI/8;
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
    
    // Calculate diff to expected result:
    gsl_vector *diff  = gsl_vector_alloc(3);
    gsl_vector_memcpy(diff, v_abc);
    gsl_vector_sub(diff, v_abc_expec);
    
    // Assert test:
    mu_assert("error: for v_dq0 = [92.3880, -38.2683, 0], v_abc != [0, -86.6025, 86.6025]", gsl_blas_dnrm2(diff) < tol);
    
    return 0;
}

static char* all_tests() {
    mu_run_test(test_inverse_park);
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