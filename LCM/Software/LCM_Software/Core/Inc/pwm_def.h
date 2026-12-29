#ifndef PWM_DEF_H
#define PWM_DEF_H

#include <stdint.h>
#include "tim.h"

typedef enum{
    PWM_CLIGNO_DROIT = 0, 
    PWM_CLIGNO_GAUCHE = 1,
    PWM_LED_CLIGNO_G = 2,
    PWM_LED_CLIGNO_D = 3,
    NB_PWM,
}nom_pwm_e;

typedef struct {
    const char *fct_pwm;
    TIM_HandleTypeDef *htim;
    uint32_t channel;      
} definition_pwm_t;

const definition_pwm_t *GetPWM(nom_pwm_e nom);
void start_pwm(nom_pwm_e nom);
void stop_pwm(nom_pwm_e nom);
void init_pwm_channel(void);

#endif // PWM_DEF_H