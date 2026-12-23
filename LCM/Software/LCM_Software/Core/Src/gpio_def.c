#include "gpio_def.h"
#include "stm32g0xx_hal.h"

static const definition_gpio_t gpio_definitions[NB_GPIO] = {
    {"PGOOD", GPIOB, GPIO_PIN_9, GPIO_MODE_IT_RISING_FALLING},
    {"BT_CLIGNO_G", GPIOD, GPIO_PIN_3, GPIO_MODE_IT_RISING_FALLING},
    {"BT_CLIGNO_D", GPIOD, GPIO_PIN_2, GPIO_MODE_IT_RISING_FALLING},
    {"BT_FEUX_AR", GPIOD, GPIO_PIN_1, GPIO_MODE_IT_RISING_FALLING},
    {"BT_WARNING", GPIOD, GPIO_PIN_0, GPIO_MODE_IT_RISING_FALLING},
    {"PEDALE_FREIN", GPIOA, GPIO_PIN_15, GPIO_MODE_IT_RISING_FALLING},
    {"DEN_G_CLIGNO", GPIOC, GPIO_PIN_7, GPIO_MODE_OUTPUT_PP},
    {"DEN_D_CLIGNO", GPIOC, GPIO_PIN_6, GPIO_MODE_OUTPUT_PP},
    {"EN_FEUX_D", GPIOA, GPIO_PIN_9, GPIO_MODE_OUTPUT_PP},
    {"DEN_FEUX_D", GPIOA, GPIO_PIN_8, GPIO_MODE_OUTPUT_PP},
    {"EN_FEUX_G", GPIOB, GPIO_PIN_15, GPIO_MODE_OUTPUT_PP},
    {"DEN_FEUX_G", GPIOB, GPIO_PIN_14, GPIO_MODE_OUTPUT_PP},
    {"LED_FEUX_STOP", GPIOB, GPIO_PIN_12, GPIO_MODE_OUTPUT_PP},
    {"LED_FEUX_ARR", GPIOB, GPIO_PIN_11, GPIO_MODE_OUTPUT_PP},
    {"LED_DEFAUT_CLIGNO_D", GPIOB, GPIO_PIN_10, GPIO_MODE_OUTPUT_PP},
    {"LED_DEFAUT_CLIGNO_G", GPIOB, GPIO_PIN_2, GPIO_MODE_OUTPUT_PP},
    // {"LED_CLIGNO_D", GPIOB, GPIO_PIN_1, GPIO_MODE_OUTPUT_PP},
    // {"LED_CLIGNO_G", GPIOB, GPIO_PIN_0, GPIO_MODE_OUTPUT_PP},
    {"EN_STOP_AR", GPIOA, GPIO_PIN_7, GPIO_MODE_OUTPUT_PP},
    {"DEN_STOP_AR", GPIOA, GPIO_PIN_5, GPIO_MODE_OUTPUT_PP}};

const definition_gpio_t *GetGPIO(nom_gpio_e nom)
{
    if (nom >= NB_GPIO)
    {
        return NULL;
    }
    return &gpio_definitions[nom];
}

void set_gpio(nom_gpio_e nom)
{
    const definition_gpio_t *gpio_def = GetGPIO(nom);

    if (gpio_def->Mode == GPIO_MODE_OUTPUT_PP)
    {
        HAL_GPIO_WritePin(gpio_def->port_gpio, gpio_def->pin_number, GPIO_PIN_SET);
    }
}

void reset_gpio(nom_gpio_e nom)
{
    const definition_gpio_t *gpio_def = GetGPIO(nom);
    if (gpio_def->Mode == GPIO_MODE_OUTPUT_PP)
    {
        HAL_GPIO_WritePin(gpio_def->port_gpio, gpio_def->pin_number, GPIO_PIN_RESET);
    }
}