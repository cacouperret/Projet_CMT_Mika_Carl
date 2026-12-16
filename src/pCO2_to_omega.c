#include <math.h>
#include "pCO2_to_omega.h"

#define MAX_ITER 100
#define TOL 1.0e-12

carb_params carb_default_params(void)
{
    carb_params p = {
        .KH = 3.8e-2, 
        .K1 = 1e-6, 
        .K2 = 9e-10, 
        .Kw = 5e-14,
        .KBp = 2.2e-9, 
        .BT = 4.7e-4, 
        .TA = 2.55e-3,
        .K_ar = 7e-7, 
        .Ca = 1.11e-2
    };
    return p;
}


static double f_H(const carb_params *p, double C, double H)
{      
    /* Alkalinity balance: f(H) = HCO3 + 2CO3 + B(OH)4 + OH - H - TA  (C = [CO2*]) */
    return p->K1 * C / H
         + 2.0 * p->K1 * p->K2 * C / (H * H)
         + p->KBp * p->BT / (p->KBp + H)
         + p->Kw / H - H - p->TA;
}


static double fp_H(const carb_params *p, double C, double H)
{   
    /* f'(H) */
    return -p->K1 * C / (H * H)
         - 4.0 * p->K1 * p->K2 * C / (H * H * H)
         - p->KBp * p->BT / ((p->KBp + H) * (p->KBp + H))
         - p->Kw / (H * H) - 1.0;
}

double pco2_to_omega(const carb_params *p, double pco2_atm)
{
    double C = p->KH * pco2_atm;          /* [CO2*] = KH * pCO2 */
    double H = pow(10.0, -8.1);           /* initial guess: pH ~ 8.1 */

    for (int i = 0; i < MAX_ITER; i++) {  /* Newton's method on f(H) = 0 */
        double dH = f_H(p, C, H) / fp_H(p, C, H);
        H = (H - dH > 0.0) ? H - dH : H / 10.0;
        /*Stop: |ΔH| < TOL · H(n+1) (convergence) or MAX_ITER reached.*/
        if (fabs(dH) < TOL * H) break;
    }

    double co3 = p->K1 * p->K2 * C / (H * H);   /* [CO3^2-] */
    return p->Ca * co3 / p->K_ar;               /* Omega = [Ca][CO3] / K_ar */
}