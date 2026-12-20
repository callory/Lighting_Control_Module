#include "tests.h"
#include "gpio_def.h"
#include <stdio.h>
#include "stm32g0xx_hal.h"
#include "usart.h"
#include <stdlib.h>

/*TODO
- GPIO :
-> une fonction de tests pour les entrées où on lit le niveau logique des entrées et on les affiches dans le terminal (sous forme de tableau)
-> une fonction de tests pour les sorties où on va pouvoir choisir depuis le terminal quel niveau logique à mettre et sur quelles sorties (si essaie d'écrire sur entrée => ca ne marche pas) */

void test_gpio_inputs(void)
{
    printf("%-22s %s\r\n", "NOM", "NIVEAU");
    printf("---------------------- ------\r\n");

    for (nom_gpio_e nom = 0; nom < NB_GPIO; nom++)
    {
        const definition_gpio_t *gpio_def = GetGPIO(nom);
        if (gpio_def != NULL && gpio_def->Mode == GPIO_MODE_INPUT)
        {
            GPIO_PinState pin_state = HAL_GPIO_ReadPin(gpio_def->port_gpio, gpio_def->pin_number);
            printf("%-22s %d\r\n", gpio_def->fct_gpio, pin_state);
        }
    }
}

void test_gpio_outputs(void)
{
    const definition_gpio_t *g = NULL;
    uint8_t logical_level = 0;
    uint8_t output[3] = {0};

    printf(" Sortie à tester :");
    fflush(stdout);
    HAL_UART_Receive(&huart1, output, 2, HAL_MAX_DELAY);
    uint8_t output_to_test = atoi((char *)output);

    if (output_to_test >= NB_GPIO)
    {
        printf("Sortie invalide.\r\n");
        return;
    }
    else
    {
        g = GetGPIO(output_to_test);
        printf("%s\r\n", g->fct_gpio);

        if (g == NULL || g->Mode != GPIO_MODE_OUTPUT_PP)
        {
            printf("Sortie invalide.\r\n");
            return;
        }
    }

    printf("Niveau pour %s (0 ou 1) : ", g->fct_gpio);
    fflush(stdout);
    HAL_UART_Receive(&huart1, &logical_level, 1, HAL_MAX_DELAY);
    printf("%c\r\n", logical_level);

    if (logical_level == '0' || logical_level == '1')
    {
        HAL_GPIO_WritePin(g->port_gpio, g->pin_number,
                          (logical_level == '1') ? GPIO_PIN_SET : GPIO_PIN_RESET);
        printf("Sortie %s mise a %c\r\n", g->fct_gpio, logical_level);
    }
    else
    {
        printf("Niveau invalide.\r\n");
    }
}


void fct_test(void){
    uint8_t input_caracter;
    HAL_UART_Receive(&huart1, &input_caracter, 1, 0);
    switch (input_caracter)
    {
        case 'i':
            test_gpio_inputs();
            input_caracter = 0; // Reset input_caracter after processing
            break;
        case 'o':
            test_gpio_outputs();
            input_caracter = 0; // Reset input_caracter after processing
            break;
        default:
            //printf("Commande invalide. Utilisez 'i' pour tester les entrées ou 'o' pour tester les sorties.\r\n");
            break;
    }
}