#ifndef TRIG_APPROX_H
#define TRIG_APPROX_H


float polyfit_cos1q(float phi);

void get_approx_sin_cos(float phi, float* cosphi, float* sinphi);

void ab_2_dq(float a, float b, float phi, float* d, float* q);

#endif