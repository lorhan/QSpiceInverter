// Automatically generated C++ file on Sat Jan  6 23:01:06 2024
//
// To build with Digital Mars C++ Compiler: 
//
//    dmc -mn -WD pll_v01.cpp kernel32.lib
//    dmc -mn -WD pll_v01.cpp auxfile_01.cpp kernel32.lib
//    dmc -mn -WD pll_v01.cpp auxfile_01.cpp transfer_function.cpp kernel32.lib
//    dmc -mn -WD pll_v01.cpp auxfile_01.cpp transfer_function.cpp trig_approx.cpp kernel32.lib

#include "transfer_function.h"
#include "trig_approx.h"
#include "xin.h"

union uData
{
   bool b;
   char c;
   unsigned char uc;
   short s;
   unsigned short us;
   int i;
   unsigned int ui;
   float f;
   double d;
   long long int i64;
   unsigned long long int ui64;
   char *str;
   unsigned char *bytes;
};

// int DllMain() must exist and return 1 for a process to load the .DLL
// See https://docs.microsoft.com/en-us/windows/win32/dlls/dllmain for more information.
int __stdcall DllMain(void *module, unsigned int reason, void *reserved) { return 1; }

// #undef pin names lest they collide with names in any header file(s) you might include.
#undef in
#undef out
#undef clk
#undef Hd
#undef Hq

extern "C" __declspec(dllexport) void pll_v01(void **opaque, double t, union uData *data)
{
   double  in  = data[0].d; // input
   int     clk = data[1].i; // input
   double &out = data[2].d; // output
   double &Hq = data[3].d; // output
   double &Hd = data[4].d; // output


   static int clk_old = 0;
   static double res_out = 0;
   static double res_hd = 0;
   static double res_hq = 0;

   const float TWO_PI = 2*3.141592653589793;


   if(clk_old==0 && clk>0)
   {
      const float wff = 2*3.1415*50;
      static int init = 0;
      static int cnt = 0;

      static float phi = 0;
      float vqref = 0;

      
      float resHq, resHd;

      if(init++ == 0)
      {
         tf_SOGI(UPDATE_PARAMS, 0, 50.0, &resHd, &resHq);
         tf_PI(UPDATE_PARAMS,0,1,0.8);
      }
      
      tf_SOGI(RUN_SAMPLE, in, 0, &resHd, &resHq);
      // tf_SOGI(RUN_SAMPLE, xin[cnt++], 0, &resHd, &resHq);

      float vd, vq;
      ab_2_dq(resHq, resHd, phi, &vd, &vq);


      float w = tf_PI(RUN_SAMPLE,vqref - vq,0,0) + wff;
      
      phi = tf_integral(RUN_SAMPLE,w);
      while(phi>TWO_PI) phi -= TWO_PI;

      float f = w/TWO_PI;
      
      res_out = f;
      res_hd = resHd;
      res_hq = resHq;
   }


   clk_old = clk;

   out = res_out;
   Hd = res_hd;
   Hq = res_hq;



// Implement module evaluation code here:

}
