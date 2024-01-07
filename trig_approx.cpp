


#include "trig_approx.h"




float polyfit_cos1q(float phi)
{
    /* 
    y = f(x) = b0 + b1*x + b2*(x^2) + b3*(x^3)    (I)
             = b0 + b1*x + b2(x*x) + b3 (x*x*x)   (II)
             = b0 + x*(b1 + x*(b2 + b3*x))        (III)

    (III) uses the least amount of multiplication operations,
    thus it is the form of (I) we implement.
    */

    const float b0 = 1.00078723;
    const float b1 = 0.02235967;
    const float b2 = -0.595707;
    const float b3 = 0.1120634;

    return b0 + phi*(b1 + phi*(b2 + b3*phi));
}



void get_approx_sin_cos(float phi, float* cosphi, float* sinphi)
{
    const float pi = 3.141592653589793;
    const float DEG_90 =  pi/2.0;
    const float DEG_180 = pi;
    const float DEG_270 = 3*pi/2.0;
    const float DEG_360 = 2*pi;
    const float PHIMAX = 2*pi;

    /* Maps angles >360 to its <360 equivalent */
    /* In the way the code is meant to be used/run, phi should
    always be >=0. In case of some change in the code which
    results in the possibility of phi<0, we find its equivalent positive. */
    int phi_neg = 0;
    if(phi<0)
    {
        phi_neg = 1;
        phi *= -1;
    }
    while(phi>PHIMAX) phi -= PHIMAX;
    if(phi_neg>0) phi = PHIMAX - phi;


    /* Uses mapping of both sine and sine of arbitrary angles to 
    the equivalent 1st quadrant cosine and then calculates the 
    polynomial approximation */
    if(phi < DEG_90)
    {
        *cosphi = polyfit_cos1q(phi);
        *sinphi = polyfit_cos1q(DEG_90 - phi);
    }
    else if(phi < DEG_180)
    {
        *cosphi = -polyfit_cos1q(DEG_180 - phi);
        *sinphi = polyfit_cos1q(phi - DEG_90);
    }
    else if(phi < DEG_270)
    {
        *cosphi = -polyfit_cos1q(phi - DEG_180);
        *sinphi = -polyfit_cos1q(DEG_270 - phi);
    }
    else
    {
        *cosphi = polyfit_cos1q(DEG_360 - phi);
        *sinphi = -polyfit_cos1q(phi - DEG_270);
    }

}


void ab_2_dq(float a, float b, float phi,float* d, float* q)
{
    float cosphi, sinphi;
    get_approx_sin_cos(phi, &cosphi, &sinphi);
    *d = (a*cosphi) - (b*sinphi);
    *q = (a*sinphi) + (b*cosphi);
}
