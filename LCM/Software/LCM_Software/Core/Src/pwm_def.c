#include "pwm_def.h"
#include <stdio.h>
#include "string.h"

static const definition_pwm_t pwm_definitions[NB_PWM] = {
    {"CLIGNO_DROIT", &htim15, TIM_CHANNEL_1},
    {"CLIGNO_GAUCHE", &htim15, TIM_CHANNEL_2}};

const definition_pwm_t *GetPWM(nom_pwm_e nom)
{
    if (nom >= NB_PWM)
    {
        return NULL;
    }
    return &pwm_definitions[nom];
}

void start_pwm(nom_pwm_e nom)
{
    const definition_pwm_t *pwm_def = GetPWM(nom);
    if (pwm_def != NULL)
    {
        if (strcmp(pwm_def->fct_pwm, "CLIGNO_DROIT") == 0)
        {
            HAL_TIMEx_PWMN_Start(pwm_def->htim, pwm_def->channel);
        }
        else if (strcmp(pwm_def->fct_pwm, "CLIGNO_GAUCHE") == 0)
        {
            HAL_TIM_PWM_Start(pwm_def->htim, pwm_def->channel);
        }
    }
}

void stop_pwm(nom_pwm_e nom)
{
    const definition_pwm_t *pwm_def = GetPWM(nom);
    if (pwm_def != NULL)
    {
        if (strcmp(pwm_def->fct_pwm, "CLIGNO_DROIT") == 0)
        {
            HAL_TIMEx_PWMN_Stop(pwm_def->htim, pwm_def->channel);
        }
        else if (strcmp(pwm_def->fct_pwm, "CLIGNO_GAUCHE") == 0)
        {
            HAL_TIM_PWM_Stop(pwm_def->htim, pwm_def->channel);
        }
    }
}