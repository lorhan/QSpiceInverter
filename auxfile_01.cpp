#include "auxfile_01.h"



double myfun01(double xin)
{
    static double x = 0;
    x ++;
    return x;
}