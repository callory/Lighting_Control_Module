#include "stdlib.h"
#include "pwm_def.h"
#include "gpio_def.h"
#include "stm32g0xx_hal.h"
#include <stdio.h>

///////////////////////////////////////////////////////////////////////////
/*TODO
- Une fonction principale qui va observer les entrées et agir sur les sorties en conséquence (ex: si on appuie sur le bouton cligno gauche => on démarre le cligno gauche)
- La fonction regardera également le courant renvoyé par les BTS5030-1EJA pour détecter si une ampoule est grillée (ex: si on démarre le cligno gauche et que le courant est trop faible => on allume la LED défaut cligno gauche)
- La fonction principale sera appelée dans le main.c
*/
///////////////////////////////////////////////////////////////////////////

////////////// DÉCLARATION DES VARIABLES GLOBALES /////////////////////////
static volatile uint16_t flag_evt_pin = 0;
////////////// FONCTIONS PRIVÉES /////////////////////////
// flag_evt_pin permet de mettre à 1 les bits des GPIO qui ont changé d'état (16 bits pour 16 GPIO)
void exti_event(uint16_t GPIO_Pin)
{
    // Cette fonction est appelée lorsqu'une interruption sur un GPIO d'entrée est déclenchée
    // Vous pouvez ajouter ici le code pour gérer l'événement d'interruption
    flag_evt_pin |= GPIO_Pin; // Mettre à jour le flag pour indiquer qu'une interruption a été déclenchée
}

// déclencher par l'EXTI (interruption sur GPIO) pour les broches configurées en entrée
// Appel exti_event() pour gérer l'événement d'interruption
void HAL_GPIO_EXTI_Rising_Callback(uint16_t GPIO_Pin) { exti_event(GPIO_Pin); }
void HAL_GPIO_EXTI_Falling_Callback(uint16_t GPIO_Pin) { exti_event(GPIO_Pin); }

void changed_output_lcm(nom_gpio_e nom)
{
    const definition_gpio_t *gpio_def = GetGPIO(nom);
    const definition_gpio_t *bt_warning = GetGPIO(BT_WARNING_GPIO);

    // Vérifie si le GPIO est valide et si son état a changé sinon on passe au suivant
    if (gpio_def == NULL)
    {
        return;
    }

    switch (nom)
    {
    case BT_FEUX_AR_GPIO:

        if (HAL_GPIO_ReadPin(gpio_def->port_gpio, gpio_def->pin_number) == GPIO_PIN_RESET)
        {
            set_gpio(EN_FEUX_D_GPIO);
            set_gpio(EN_FEUX_G_GPIO);
        }
        else
        {
            reset_gpio(EN_FEUX_D_GPIO);
            reset_gpio(EN_FEUX_G_GPIO);
        }
        break;

    case BT_CLIGNO_G_GPIO:

        if (HAL_GPIO_ReadPin(gpio_def->port_gpio, gpio_def->pin_number) == GPIO_PIN_RESET)
        {
            start_pwm(PWM_LED_CLIGNO_G);
            start_pwm(PWM_CLIGNO_GAUCHE);
        }
        else if (HAL_GPIO_ReadPin(bt_warning->port_gpio, bt_warning->pin_number) != GPIO_PIN_RESET && HAL_GPIO_ReadPin(gpio_def->port_gpio, gpio_def->pin_number) != GPIO_PIN_RESET)
        {
            stop_pwm(PWM_CLIGNO_GAUCHE);
            stop_pwm(PWM_LED_CLIGNO_G);
        }
        break;
    case BT_CLIGNO_D_GPIO:

        if (HAL_GPIO_ReadPin(gpio_def->port_gpio, gpio_def->pin_number) == GPIO_PIN_RESET)
        {
            start_pwm(PWM_LED_CLIGNO_D);
            start_pwm(PWM_CLIGNO_DROIT);
        }
        else if (HAL_GPIO_ReadPin(bt_warning->port_gpio, bt_warning->pin_number) != GPIO_PIN_RESET && HAL_GPIO_ReadPin(gpio_def->port_gpio, gpio_def->pin_number) != GPIO_PIN_RESET)
        {
            stop_pwm(PWM_CLIGNO_DROIT);
            stop_pwm(PWM_LED_CLIGNO_D);
        }
        break;
    case PEDALE_FREIN_GPIO:
        if (HAL_GPIO_ReadPin(gpio_def->port_gpio, gpio_def->pin_number) == GPIO_PIN_RESET)
        {
            reset_gpio(EN_STOP_AR_GPIO);
        }
        else if (HAL_GPIO_ReadPin(gpio_def->port_gpio, gpio_def->pin_number) == GPIO_PIN_SET)
        {
            set_gpio(EN_STOP_AR_GPIO);
        }
        break;
    case BT_WARNING_GPIO:
        const definition_gpio_t *g_cg = GetGPIO(BT_CLIGNO_G_GPIO);
        const definition_gpio_t *g_cd = GetGPIO(BT_CLIGNO_D_GPIO);

        if (HAL_GPIO_ReadPin(gpio_def->port_gpio, gpio_def->pin_number) == GPIO_PIN_RESET)
        {
            start_pwm(PWM_LED_CLIGNO_D);
            start_pwm(PWM_LED_CLIGNO_G);
            start_pwm(PWM_CLIGNO_DROIT);
            start_pwm(PWM_CLIGNO_GAUCHE);
        }
        else if (HAL_GPIO_ReadPin(g_cd->port_gpio, g_cd->pin_number) == GPIO_PIN_RESET && HAL_GPIO_ReadPin(gpio_def->port_gpio, gpio_def->pin_number) != GPIO_PIN_RESET)
        {
            stop_pwm(PWM_CLIGNO_GAUCHE);
            stop_pwm(PWM_LED_CLIGNO_G);
        }
        else if (HAL_GPIO_ReadPin(g_cg->port_gpio, g_cg->pin_number) == GPIO_PIN_RESET && HAL_GPIO_ReadPin(gpio_def->port_gpio, gpio_def->pin_number) != GPIO_PIN_RESET)
        {
            stop_pwm(PWM_CLIGNO_DROIT);
            stop_pwm(PWM_LED_CLIGNO_D);
        }
        else
        {
            stop_pwm(PWM_CLIGNO_DROIT);
            stop_pwm(PWM_CLIGNO_GAUCHE);
            stop_pwm(PWM_LED_CLIGNO_G);
            stop_pwm(PWM_LED_CLIGNO_D);
        }
        break;
    default:
        break;
    }
}

////////////// FONCTIONS PUBLIQUES /////////////////////////
void app_lcm_init(void)
{
    for (nom_gpio_e nom = 0; nom < NB_GPIO; nom++)
    {
        const definition_gpio_t *gpio_def = GetGPIO(nom);
        if (gpio_def == NULL)
        {
            continue;
        }
        changed_output_lcm(nom); // Appelle la fonction pour gérer le changement d'état du GPIO
    }
}

void app_lcm_run(void)
{
    /*TODO
    - Attends un changement d'état sur une broche
    - switch case qui regarde quel GPIO d'entrée a changé et agit sur les sorties en conséquence
    */
    // printf("app_lcm_run\r\n");

    uint16_t pin_state_changed;

    __disable_irq(); // désactive les interruptions
    pin_state_changed = flag_evt_pin;
    flag_evt_pin = 0;
    __enable_irq(); // réactive les interruptions

    if (pin_state_changed == 0)
    {
        return; // Aucun événement à traiter
    }
    // parcours la table des GPIO pour voir quel GPIO a changé d'état
    for (nom_gpio_e nom = 0; nom < NB_GPIO; nom++)
    {
        const definition_gpio_t *gpio_def = GetGPIO(nom);
        if (gpio_def == NULL || !(pin_state_changed & gpio_def->pin_number))
        {
            continue;
        }
        changed_output_lcm(nom); // Appelle la fonction pour gérer le changement d'état du GPIO
    }
}