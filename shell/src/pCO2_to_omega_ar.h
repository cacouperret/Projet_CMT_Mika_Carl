#ifndef PCO2_TO_OMEGA_AR_H
#define PCO2_TO_OMEGA_AR_H

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    double KH;    /* mol/(kg·atm) */
    double K1;
    double K2;
    double Kw;
    double KBp;
    double BT;    /* mol/kg */
    double TA;    /* eq/kg  */
    double K_ar;  /* mol²/kg² */
    double Ca;    /* mol/kg */
} carb_params;

carb_params carb_default_params(void);

double co2_star_from_pco2(double KH, double pCO2_atm);
double hco3_from_h(double K1, double co2_star, double H);
double co3_from_h(double K1, double K2, double co2_star, double H);

double solve_H_from_TA(double K1, double K2, double co2_star,
                       double KBp, double BT, double Kw, double TA);

double omega_aragonite(double Ca, double co3, double K_ar);

double pco2_to_co3(double KH, double pCO2_atm,
                   double K1, double K2,
                   double KBp, double BT, double Kw,
                   double TA);

void carb_batch(const carb_params *p, const double *pco2_atm, int n,
                double *co3, double *omega);

#ifdef __cplusplus
}
#endif

#endif /* PCO2_TO_OMEGA_AR_H */
