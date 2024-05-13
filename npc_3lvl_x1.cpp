// Automatically generated C++ file on Fri May 10 11:10:38 2024
//
// To build with Digital Mars C++ Compiler:
//
//    dmc -mn -WD npc_3lvl_x1.cpp kernel32.lib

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
#undef Utri
#undef Uref
#undef s1
#undef s2
#undef s3
#undef s4

extern "C" __declspec(dllexport) void npc_3lvl_x1(void **opaque, double t, union uData *data)
{
   double  Utri = data[0].d; // input
   double  Uref = data[1].d; // input
   double &s1   = data[2].d; // output
   double &s2   = data[3].d; // output
   double &s3   = data[4].d; // output
   double &s4   = data[5].d; // output


// Implement module evaluation code here:
   const double threshold_dead_time = 0.05;
   float Utrineg = -Utri;

   if(Uref > Utri)
   {
      if(Uref - Utri > threshold_dead_time) s1 = 5;
      else s1 = 0;
      // s1 = 5;
      s3 = 0;
   }
   else
   {
      s1 = 0;
      // s3 = 5;

      if(Utri-Uref > threshold_dead_time) s3 = 5;
      else s3 = 0;
   }

   if(Uref > Utrineg)
   {
      if(Uref-Utrineg > threshold_dead_time) s2 = 5;
      else s2 = 0;
      s4 = 0;
   }
   else
   {
      s2 = 0;
      if(Utrineg - Uref > threshold_dead_time) s4 = 5;
      else s4 = 0;
   }



}
