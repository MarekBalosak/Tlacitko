#include "main.h"
#include "daughterboard.h"
#include "delay.h"
#include "milis.h"
#include <stdbool.h>
#include <stm8s.h>


#define LED2_PORT GPIOG
#define LED2_PIN GPIO_PIN_5


void init(void)
{
    CLK_HSIPrescalerConfig(CLK_PRESCALER_HSIDIV1); // taktovani MCU na 16MHz
    GPIO_Init(LED2_PORT, LED2_PIN, GPIO_MODE_OUT_PP_HIGH_SLOW);
    GPIO_Init(DB_S1_PORT, DB_S1_PIN, GPIO_MODE_IN_PU_NO_IT);
    init_milis();
}

int main(void)
{
    uint32_t time = 0;
    bool s1_is_push = false;

    init();


    while (1) {

        if (milis() - time > 20) {
           time = milis();

            if (PUSH(DB_S1) && ! s1_is_push) {
                REVERSE(LED2);
            }
            s1_is_push = PUSH(DB_S1);
        }
    }
}


/*-------------------------------  Assert -----------------------------------*/
#include "__assert__.h"
