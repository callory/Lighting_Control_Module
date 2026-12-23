#include "stdlib.h"
#include "pwm_def.h"
#include "gpio_def.h"


///////////////////////////////////////////////////////////////////////////
/*TODO
- Une fonction principale qui va observer les entrées et agir sur les sorties en conséquence (ex: si on appuie sur le bouton cligno gauche => on démarre le cligno gauche)
- La fonction regardera également le courant renvoyé par les BTS5030-1EJA pour détecter si une ampoule est grillée (ex: si on démarre le cligno gauche et que le courant est trop faible => on allume la LED défaut cligno gauche)
- La fonction principale sera appelée dans le main.c
*/
///////////////////////////////////////////////////////////////////////////


void app_lcm_run(void)
{
    /*TODO 
    - Attends un changement d'état sur une broche
    - switch case qui regarde quel GPIO d'entrée a changé et agit sur les sorties en conséquence 
    */
   
}