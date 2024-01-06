// Automatically generated C++ file on Sat Jan  6 23:01:06 2024
//
// To build with Digital Mars C++ Compiler: 
//
//    dmc -mn -WD pll_v01.cpp kernel32.lib
//    dmc -mn -WD pll_v01.cpp auxfile_01.cpp kernel32.lib
//    dmc -mn -WD pll_v01.cpp auxfile_01.cpp transfer_function.cpp kernel32.lib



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

extern "C" __declspec(dllexport) void pll_v01(void **opaque, double t, union uData *data)
{
   double  in  = data[0].d; // input
   int     clk = data[1].i; // input
   double &out = data[2].d; // output


   static int clk_old = 0;
   static double res_out = 0;


   if(clk_old==0 && clk>0)
   {
      res_out = in+1;
   }


   clk_old = clk;

   out = res_out;



// Implement module evaluation code here:

}
