/*
 * pco2_to_omega_ar.c
 * Systeme des carbonates : pCO2 -> [CO3^2-] -> Omega_aragonite
 * Unites : mol/kg pour les concentrations, atm pour la pCO2.
 */

#include <math.h>
#include "pCO2_to_omega_ar.h"

carb_params carb_default_params(void)
{
    carb_params p;
    p.KH   = 3.8e-2; 
    p.K1   = 1e-6;
    p.K2   = 9e-10;
    p.Kw   = 5e-14;
    p.KBp  = 2.2e-9;
    p.BT   = 4.7e-4;
    p.TA   = 2.55e-3;
    p.K_ar = 7e-7;
    p.Ca   = 1.11e-2;
    return p;
}

#define MAX_ITER 100
#define TOL 1.0e-12

/* Step 1 : [CO2*] = KH * pCO2 */
double co2_star_from_pco2(double KH, double pCO2_atm)
{
    return KH * pCO2_atm;
}

/* Step 2a : [HCO3-] /////----on garde la fonction pcq elle sert a rien dcp-----///// */
double hco3_from_h(double K1, double co2_star, double H)
{
    return K1 * co2_star / H;
}

/* Step 2b : [CO3^2-] */
double co3_from_h(double K1, double K2, double co2_star, double H)
{
    return K1 * K2 * co2_star / (H * H);
}

/* Step 3 : f(H) = HCO3 + 2 CO3 + B(OH)4 + OH - H - TA */
static double f_H(double H, double K1, double K2, double C,
                  double KBp, double BT, double Kw, double TA)
{
    return (K1 * C / H
          + 2.0 * K1 * K2 * C / (H * H)
          + KBp * BT / (KBp + H)
          + Kw / H
          - H
          - TA);
}

/* f'(H) */
static double fp_H(double H, double K1, double K2, double C,
                   double KBp, double BT, double Kw)
{
    return (-K1 * C / (H * H)
          - 4.0 * K1 * K2 * C / (H * H * H)
          - KBp * BT / ((KBp + H) * (KBp + H))
          - Kw / (H * H)
          - 1.0);
}

double solve_H_from_TA(double K1, double K2, double co2_star,
                       double KBp, double BT, double Kw, double TA)
{
    double H = pow(10.0, -8.1);   /* pH initial ~ 8.1 */
    int i;

    for (i = 0; i < MAX_ITER; i++) {
        double f  = f_H(H, K1, K2, co2_star, KBp, BT, Kw, TA);
        double fp = fp_H(H, K1, K2, co2_star, KBp, BT, Kw);

        if (fabs(fp) < 1.0e-30) break;

        double dH   = f / fp;
        double Hnew = H - dH;
        if (Hnew <= 0.0) Hnew = H / 10.0;
        H = Hnew;

        if (fabs(dH) < TOL * H) break;
    }
    return H;
}

/* Step 4 : Omega = [Ca][CO3] / K_ar */
double omega_aragonite(double Ca, double co3, double K_ar)
{
    return Ca * co3 / K_ar;
}

double pco2_to_co3(double KH, double pCO2_atm,
                   double K1, double K2,
                   double KBp, double BT, double Kw,
                   double TA)
{
    double co2_star = co2_star_from_pco2(KH, pCO2_atm);
    double H        = solve_H_from_TA(K1, K2, co2_star, KBp, BT, Kw, TA);
    return co3_from_h(K1, K2, co2_star, H);
}

void carb_batch(const carb_params *p, const double *pco2_atm, int n,
                double *co3, double *omega)
{
    int i;
    for (i = 0; i < n; i++) {
        co3[i]   = pco2_to_co3(p->KH, pco2_atm[i], p->K1, p->K2,
                               p->KBp, p->BT, p->Kw, p->TA);
        omega[i] = omega_aragonite(p->Ca, co3[i], p->K_ar);
    }
}
