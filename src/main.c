#include <stdio.h>
#include "pCO2_to_omega_ar.h"

int main(void)
{
    carb_params p = carb_default_params();
    double pCO2 = 0.000427;   /* atm */
    double co3, omega;

    carb_batch(&p, &pCO2, 1, &co3, &omega);

    printf("[CO3^2-] = %.6e mol/kg\n", co3); /////----ca on peut enlever?-----/////
    printf("Omega_ar = %.3f\n", omega);
    return 0;
}