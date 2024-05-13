

#include "transfer_function.h"




float tf_Hd(enum tf_enum_action action, float xnew, sogi_adaptive_params* adapt_params)
{
    /* Declaration of the value to be returned */
    float y0;

    /* Declare arrays for coefx and coefy 
    (These arrays must be properly initialized by calling 
    the function with action=UPDATE_PARAMS) */
    static float coefx[] = {0,0,0}; 
    static float coefy[] = {0,0}; 
    

    /* Declaring/Defining 
        - arrays for storing ring buffers rbx and rby 
        - their associated data */
    static float rbx[] = {0,0,0};
    static int idx_head_x = 0;
    const int Nx = 3;
    float x0,x1,x2;

    static float rby[] = {0,0};
    static int idx_head_y = 0;
    const int Ny = 2;
    float y1,y2;

    /* Defining the coefy array */
    if(action == UPDATE_PARAMS)
    {
        
        coefx[0] = adapt_params->coefx0;
        coefx[1] = adapt_params->coefx1;
        coefx[2] = adapt_params->coefx2;

        coefy[0] = adapt_params->coefy0;
        coefy[1] = adapt_params->coefy1;
    }



    if(action == RUN_SAMPLE)
    {
        static int cnt = 0;


        /* Add new sample to rbx head */
        rbx[idx_head_x] = xnew;

        /* Define x0,x1,x2 */
        x0 = rbx[idx_head_x];
        switch (idx_head_x)
        {
            case 0: x1=rbx[2];x2=rbx[1];break;
            case 1: x1=rbx[0];x2=rbx[2];break;
            case 2: x1=rbx[1];x2=rbx[0];break;  
        }

        /* Define y1,y2 */
        switch (idx_head_y)
        {
            case 0: y1=rby[1];y2=rby[0];break;
            case 1: y1=rby[0];y2=rby[1];break;
        }

        /* Calculate output */
        y0 = (coefx[0]*x0 + coefx[1]*x1 + coefx[2]*x2) - (coefy[0]*y1+coefy[1]*y2);

        /* Add output to rby head */
        rby[idx_head_y] = y0;

        /* update rbx and rby head indexes for next iteration's data */
        if(idx_head_y == (Ny-1)) idx_head_y = 0;
        else idx_head_y++;
        if(idx_head_x == (Nx-1)) idx_head_x = 0;
        else idx_head_x++;
    }

    if(action == RESET)
    {
        rbx[0]=0;rbx[1]=0;rbx[2]=0;
        rby[0]=0;rby[1]=0;
    }

    return y0;
}


float tf_Hq(enum tf_enum_action action, float xnew, sogi_adaptive_params* adapt_params)
{
    /* Declaration of the value to be returned */
    float y0;

    /* Declare arrays for coefx and coefy 
    (These arrays must be properly initialized by calling 
    the function with action=UPDATE_PARAMS) */
    static float coefx[] = {0,0,0}; 
    static float coefy[] = {0,0}; 
    

    /* Declaring/Defining 
        - arrays for storing ring buffers rbx and rby 
        - their associated data */
    static float rbx[] = {0,0,0};
    static int idx_head_x = 0;
    const int Nx = 3;
    float x0,x1,x2;

    static float rby[] = {0,0};
    static int idx_head_y = 0;
    const int Ny = 2;
    float y1,y2;

    /* Defining the coefy array */
    if(action == UPDATE_PARAMS)
    {
        coefx[0] = adapt_params->coefx0;
        coefx[1] = adapt_params->coefx1;
        coefx[2] = adapt_params->coefx2;

        coefy[0] = adapt_params->coefy0;
        coefy[1] = adapt_params->coefy1;
    }

    if(action == RUN_SAMPLE)
    {
        /* Add new sample to rbx head */
        rbx[idx_head_x] = xnew;

        /* Define x0,x1,x2 */
        x0 = rbx[idx_head_x];
        switch (idx_head_x)
        {
            case 0: x1=rbx[2];x2=rbx[1];break;
            case 1: x1=rbx[0];x2=rbx[2];break;
            case 2: x1=rbx[1];x2=rbx[0];break;  
        }

        /* Define y1,y2 */
        switch (idx_head_y)
        {
            case 0: y1=rby[1];y2=rby[0];break;
            case 1: y1=rby[0];y2=rby[1];break;
        }

        /* Calculate output */
        y0 = (coefx[0]*x0 + coefx[1]*x1 + coefx[2]*x2) - (coefy[0]*y1+coefy[1]*y2);

        /* Add output to rby head */
        rby[idx_head_y] = y0;

        /* update rbx and rby head indexes for next iteration's data */
        if(idx_head_y == (Ny-1)) idx_head_y = 0;
        else idx_head_y++;
        if(idx_head_x == (Nx-1)) idx_head_x = 0;
        else idx_head_x++;
    }

    if(action == RESET)
    {
        rbx[0]=0;rbx[1]=0;rbx[2]=0;
        rby[0]=0;rby[1]=0;
    }

    return y0;
}




void tf_SOGI(enum tf_enum_action action, float xnew, float f_adapt, float* resHd, float* resHq)
{

    /* Variables used when adapting the SOGI tuning frequency */    

    sogi_adaptive_params adapt_params_Hd;
    sogi_adaptive_params adapt_params_Hq;

    if(action == UPDATE_PARAMS)
    {
        const float Ts = 1.0/F_CLK_HZ;
        const float k = 0.8;
        const float pi = 3.141592653589793;
        float w = 2.0*pi*f_adapt;
        float b = w*Ts;
        float a = 2.0*k*b;
        b *= b;
        float c = a+b+4.0;
        float d = (2.0*b)-8.0;
        float e = b - a + 4.0;
        float f = k*b;

        /* coefy's are the same for both Hd and Hq */
        adapt_params_Hd.coefy0 = d/c;
        adapt_params_Hd.coefy1 = e/c;
        adapt_params_Hq.coefy0 = d/c;
        adapt_params_Hq.coefy1 = e/c;

        /* coefx's for Hd and Hq are different */
        float gd = a/c;
        adapt_params_Hd.coefx0 = gd;
        adapt_params_Hd.coefx1 = 0;
        adapt_params_Hd.coefx2 = -gd;
        
        float gq = f/c;
        adapt_params_Hq.coefx0 = gq;
        adapt_params_Hq.coefx1 = 2*gq;
        adapt_params_Hq.coefx2 = gq;
    }

    *resHd = tf_Hd(action, xnew, &adapt_params_Hd);
    *resHq = tf_Hq(action, xnew, &adapt_params_Hq);
}






float tf_PI(enum tf_enum_action action, float xnew, float Kp, float Ki)
{
    /* Declaration of the value to be returned */
    float y0;

    /* Order of both numerator and denominator is low enough 
    to dismiss ring buffer. */
    static float cx0 = 0; 
    static float cx1 = 0; 
    static float cy1 = 0; 

    static float x1 = 0;
    static float y1 = 0;


    static int cnt = 0;
    

    if(action == RESET)
    {
        x1=0;
        y1=0;
    }
    
    else if(action == UPDATE_PARAMS)
    {

        const float Ts = 1.0/F_CLK_HZ;
        float g = Kp*(2.0*Ki + Ts)/(2.0*Ki);

        cx0 = g;
        cx1 = g*(Ts-2.0*Ki)/(2.0*Ki + Ts);
        cy1 = -1.0;

    }

    else if(action == RUN_SAMPLE)
    {

        static int cnt = 0;
        float x0;

        /* Define x0,x1,x2 */
        x0 = xnew;
        /* Calculate output */
        y0 = (cx0*x0 + cx1*x1) - (cy1*y1);


        /* Update state */
        x1 = x0;
        y1 = y0;

        cnt++;
    }

    return y0;
}




float tf_integral(enum tf_enum_action action, float x0)
{
    /* Declaration of the value to be returned */
    float y0;

    /* Declare coeficients for x and y */
    static float cx0 = 0.5/F_CLK_HZ; 
    static float cx1 = 0.5/F_CLK_HZ; 
    static float cy1 = -1;
    

    /* Declaring/Defining 
        - arrays for storing ring buffers rbx and rby 
        - their associated data */
    static float x1 = 0;
    static float y1 = 0;


    if(action == RUN_SAMPLE)
    {
        /* Calculate output */
        y0 = (cx0*x0 + cx1*x1) - (cy1*y1);
        
        /* update rbx and rby head indexes for next iteration's data */
        x1 = x0;
        y1 = y0;
        
    }

    if(action == RESET)
    {
       x1 = 0;
       y1 = 0;
    }

    return y0;
}