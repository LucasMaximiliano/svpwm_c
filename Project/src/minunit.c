#include <stdio.h>
#include "minunit.h"
#include "svpwm.h"

int tests_run = 0;

//static char *test_inverse_park() {
//    
//    mu_assert("error: for v_dq0 = [92.910, -38.484, 0], v_abc != [0, -58.061, 58.061]", v_abc == );
//}

int main()
{
    gsl_vector *v_abc = gsl_vector_alloc(3);
    double v_dq0_entries[] = {
        92.910,
        -38.484,
        0
    };
    gsl_vector_view v_dq0_view = gsl_vector_view_array(v_dq0_entries, 3);
    gsl_vector *v_dq0 = &v_dq0_view.vector;
    
    inverse_park(v_abc, v_dq0, M_PI/8);
    
    for (int i = 0; i < 3; i++) {
        printf("%g ", gsl_vector_get(v_abc, i));
    }
    printf("\n");

    return 0;
}