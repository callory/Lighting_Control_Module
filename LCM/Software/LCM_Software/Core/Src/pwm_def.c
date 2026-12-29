#include "pwm_def.h"
#include <stdio.h>
#include "string.h"

static const definition_pwm_t pwm_definitions[NB_PWM] = {
    {"CLIGNO_DROIT", &htim15, TIM_CHANNEL_1},
    {"CLIGNO_GAUCHE", &htim15, TIM_CHANNEL_2},
    {"LED_CLIGNO_G", &htim3, TIM_CHANNEL_3},
    {"LED_CLIGNO_D", &htim1, TIM_CHANNEL_3}};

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

        if ((strcmp(pwm_def->fct_pwm, "CLIGNO_DROIT") == 0) || (strcmp(pwm_def->fct_pwm, "LED_CLIGNO_D") == 0))
        {
            // HAL_TIMEx_PWMN_Start(pwm_def->htim, pwm_def->channel);
            pwm_def->htim->Instance->CCER |= (TIM_CCER_CC1NE << (pwm_def->channel & 0x1FU));
        }
        else if ((strcmp(pwm_def->fct_pwm, "CLIGNO_GAUCHE") == 0) || (strcmp(pwm_def->fct_pwm, "LED_CLIGNO_G") == 0))
        {
            // HAL_TIM_PWM_Start(pwm_def->htim, pwm_def->channel);
            pwm_def->htim->Instance->CCER |= (TIM_CCER_CC1E << (pwm_def->channel & 0x1FU));
        }
    }
}

void stop_pwm(nom_pwm_e nom)
{
    const definition_pwm_t *pwm_def = GetPWM(nom);
    if (pwm_def != NULL)
    {
        if ((strcmp(pwm_def->fct_pwm, "CLIGNO_DROIT") == 0) || (strcmp(pwm_def->fct_pwm, "LED_CLIGNO_D") == 0))
        {
            // HAL_TIMEx_PWMN_Stop(pwm_def->htim, pwm_def->channel);
            pwm_def->htim->Instance->CCER &= ~(TIM_CCER_CC1NE << (pwm_def->channel & 0x1FU));
        }
        else if ((strcmp(pwm_def->fct_pwm, "CLIGNO_GAUCHE") == 0) || (strcmp(pwm_def->fct_pwm, "LED_CLIGNO_G") == 0))
        {
            // HAL_TIM_PWM_Stop(pwm_def->htim, pwm_def->channel);
            pwm_def->htim->Instance->CCER &= ~(TIM_CCER_CC1E << (pwm_def->channel & 0x1FU));
        }
        // __HAL_TIM_SET_COUNTER(pwm_def->htim,0);
    }
}

void init_pwm_channel(void)
{
    __HAL_TIM_DISABLE(&htim1);
    __HAL_TIM_DISABLE(&htim3);
    __HAL_TIM_DISABLE(&htim15);

    // 2. Remettre les compteurs à 0 et effacer les drapeaux d'interruption/update
    __HAL_TIM_SET_COUNTER(&htim15, 0);
    __HAL_TIM_SET_COUNTER(&htim1, 0);
    __HAL_TIM_SET_COUNTER(&htim3, 0);
    __HAL_TIM_CLEAR_FLAG(&htim15, TIM_FLAG_UPDATE);
    __HAL_TIM_CLEAR_FLAG(&htim1, TIM_FLAG_UPDATE);
    __HAL_TIM_CLEAR_FLAG(&htim3, TIM_FLAG_UPDATE);

    // 2. Armer les bases de temps des ESCLAVES (ils attendent le signal de TIM15)
    HAL_TIM_Base_Start(&htim1);
    HAL_TIM_Base_Start(&htim3);

    // 3. Démarrer la base de temps du MAÎTRE (lance TIM1 et TIM3 exactement en même temps)
    HAL_TIM_Base_Start(&htim15);

    HAL_TIM_PWM_Start(&htim15, TIM_CHANNEL_2);    // CLIGNO_GAUCHE
    HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_3);     // LED_CLIGNO_G
    HAL_TIMEx_PWMN_Start(&htim15, TIM_CHANNEL_1); // CLIGNO_DROIT
    HAL_TIMEx_PWMN_Start(&htim1, TIM_CHANNEL_3);  // LED_CLIGNO_D
}