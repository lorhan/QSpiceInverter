// Automatically generated C++ file on Sat Jan  6 01:01:02 2024
//
// To build with Digital Mars C++ Compiler:
//
//    dmc -mn -WD pll_v01.cpp kernel32.lib
//    dmc -mn -WD pll_v01.cpp auxfile_01.cpp kernel32.lib
//    dmc -mn -WD pll_v01.cpp auxfile_01.cpp transfer_function.cpp kernel32.lib

#include "auxfile_01.h"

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

extern "C" __declspec(dllexport) void pll_v01(void **opaque, double t, union uData *data)
{
   double  in  = data[0].d; // input
   double &out = data[1].d; // output


   // Implement module evaluation code here:

   out = myfun01(in);
}
