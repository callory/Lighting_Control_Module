#ifndef GPIO_DEF_H
#define GPIO_DEF_H

#include "stm32g070xx.h"
#include <stdint.h>


typedef enum{
    PGOOD_GPIO =0,
    BT_CLIGNO_G_GPIO = 1,
    BT_CLIGNO_D_GPIO = 2,
    BT_FEUX_AR_GPIO =3, 
    BT_WARNING_GPIO = 4, 
    PEDALE_FREIN_GPIO = 5, 
    DEN_G_CLIGNO_GPIO = 6,
    DEN_D_CLIGNO_GPIO = 7,
    EN_FEUX_D_GPIO = 8,
    DEN_FEUX_D_GPIO = 9,
    EN_FEUX_G_GPIO = 10,
    DEN_FEUX_G_GPIO = 11,
    LED_FEUX_STOP_GPIO =12,
    LED_FEUX_ARR_GPIO =13,
    LED_DEFAUT_CLIGNO_D_GPIO =14,
    LED_DEFAUT_CLIGNO_G_GPIO =15,
    LED_CLIGNO_D_GPIO =16,
    LED_CLIGNO_G_GPIO =17,
    EN_STOP_AR_GPIO = 18,
    DEN_STOP_AR_GPIO = 19,
    NB_GPIO,

}nom_gpio_e;

typedef struct {
    const char *fct_gpio;
    GPIO_TypeDef *port_gpio;
    uint16_t pin_number;
    uint32_t      Mode;   // GPIO_MODE_INPUT ou GPIO_MODE_OUTPUT_PP

}definition_gpio_t;

const definition_gpio_t *GetGPIO(nom_gpio_e nom);
void set_gpio(definition_gpio_t *gpio_def);
void reset_gpio(definition_gpio_t *gpio_def);

#endif //GPIO_DEF_H