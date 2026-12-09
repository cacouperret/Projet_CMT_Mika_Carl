#ifndef PCO2_TO_OMEGA_H
#define PCO2_TO_OMEGA_H

typedef struct {
    double KH;    /* mol/(kg·atm) */
    double K1, K2, Kw, KBp;
    double BT;    /* mol/kg */
    double TA;    /* eq/kg  */
    double K_ar;  /* mol²/kg² */
    double Ca;    /* mol/kg */
} carb_params;

carb_params carb_default_params(void);

/* pCO2 (atm) -> Omega_aragonite */
double pco2_to_omega(const carb_params *p, double pco2_atm);

#endif
