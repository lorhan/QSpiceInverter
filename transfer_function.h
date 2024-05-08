
#ifndef TRANSFER_FUNCTION_H
#define TRANSFER_FUNCTION_H

#define F_CLK_HZ 10000
typedef struct sogi_adaptive_params_struct
{
    float coefx0;
    float coefx1;
    float coefx2;
    float coefy0;
    float coefy1;
}sogi_adaptive_params;



enum tf_enum_action {RUN_SAMPLE=0,RESET=1,UPDATE_PARAMS=2};

float tf_Hd(enum tf_enum_action action, float xnew, sogi_adaptive_params* adapt_params);

float tf_Hq(enum tf_enum_action action, float xnew, sogi_adaptive_params* adapt_params);

void tf_SOGI(enum tf_enum_action action, float xnew, float f_new_adapt,float* resHd, float* resHq);

float tf_PI(enum tf_enum_action action, float xnew, float Kp, float Ki);

float tf_integral(enum tf_enum_action action, float x0);


#endif