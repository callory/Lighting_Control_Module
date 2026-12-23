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

void exti_event(uint16_t GPIO_Pin)
{
    // Cette fonction est appelée lorsqu'une interruption sur un GPIO d'entrée est déclenchée
    // Vous pouvez ajouter ici le code pour gérer l'événement d'interruption
    flag_evt_pin |= GPIO_Pin; // Mettre à jour le flag pour indiquer qu'une interruption a été déclenchée
}
void HAL_GPIO_EXTI_Rising_Callback(uint16_t GPIO_Pin) { exti_event(GPIO_Pin); }
void HAL_GPIO_EXTI_Falling_Callback(uint16_t GPIO_Pin) { exti_event(GPIO_Pin); }

////////////// FONCTIONS PUBLIQUES /////////////////////////

void app_lcm_run(void)
{
    /*TODO
    - Attends un changement d'état sur une broche
    - switch case qui regarde quel GPIO d'entrée a changé et agit sur les sorties en conséquence
    */
    // printf("app_lcm_run\r\n");

    uint16_t pin_state_changed;

    __disable_irq(); // lecture atomique du drapeau
    pin_state_changed = flag_evt_pin;
    flag_evt_pin = 0;
    __enable_irq();
    if (pin_state_changed == 0)
    {
        return; // Aucun événement à traiter
    }
    for (nom_gpio_e nom = 0; nom < NB_GPIO; nom++)
    {

        const definition_gpio_t *gpio_def = GetGPIO(nom);
        if (gpio_def == NULL || !(pin_state_changed & gpio_def->pin_number))
        {
            continue;
        }

        switch (nom)
        {
        case BT_FEUX_AR_GPIO:

            if (HAL_GPIO_ReadPin(gpio_def->port_gpio, gpio_def->pin_number) == GPIO_PIN_RESET)
            {
                set_gpio(EN_FEUX_D_GPIO);
                set_gpio(EN_FEUX_G_GPIO);
            }
            else if (HAL_GPIO_ReadPin(gpio_def->port_gpio, gpio_def->pin_number) == GPIO_PIN_SET)
            {
                reset_gpio(EN_FEUX_D_GPIO);
                reset_gpio(EN_FEUX_G_GPIO);
            }
            break;
        case BT_CLIGNO_G_GPIO:
            if (HAL_GPIO_ReadPin(gpio_def->port_gpio, gpio_def->pin_number) == GPIO_PIN_RESET)
            {
                start_pwm(PWM_CLIGNO_GAUCHE);
                set_gpio(LED_CLIGNO_G_GPIO);
            }
            else if (HAL_GPIO_ReadPin(gpio_def->port_gpio, gpio_def->pin_number) == GPIO_PIN_SET)
            {
                stop_pwm(PWM_CLIGNO_GAUCHE);
                reset_gpio(LED_CLIGNO_G_GPIO);
            }
        default:
            break;
        }
    }
}