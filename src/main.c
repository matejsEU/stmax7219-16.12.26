#include <stdbool.h>
#include <stm8s.h>
#include "main.h"
#include "milis.h"
//#include "delay.h"
//#include "uart1.h"
//#include <stdio.h>
#include "swspi.h"

void init(void)
{
    CLK_HSIPrescalerConfig(CLK_PRESCALER_HSIDIV1);      // taktovani MCU na 16MHz
    init_milis();
    //init_uart1();

    GPIOINIT(LED, GPIO_MODE_OUT_PP_LOW_SLOW);

    swspi_init();
}


int main(void)
{
  
    uint32_t time = 0;

    init();

    swspi_tx2x8(SWSPI_DECODE_MODE,0b00001111);
    swspi_tx2x8(SWSPI_SCAN_LIMIT, 7);
    swspi_tx2x8(SWSPI_INTENSITY, 1);
    swspi_tx2x8(SWSPI_SHUTDOWN, SWSPI_DISPLAY_ON);
    

    swspi_tx2x8(SWSPI_DIGIT3,3);
    swspi_tx2x8(SWSPI_DIGIT2,6);
    swspi_tx2x8(SWSPI_DIGIT1,8 | 0b10000000);
    swspi_tx2x8(SWSPI_DIGIT0,0); 
    
    swspi_tx2x8(SWSPI_DIGIT3,3);
    swspi_tx2x8(SWSPI_DIGIT2,6);
    swspi_tx2x8(SWSPI_DIGIT1,5);
    swspi_tx2x8(SWSPI_DIGIT0,0);

    uint8_t cislo = 0;

    while (1) {
        if (milis() - time > 30 ) {
            REVERSE(LED);
            swspi_tx2x8(SWSPI_DIGIT3, cislo/1000); 
            swspi_tx2x8(SWSPI_DIGIT2, cislo/100%10); 
            swspi_tx2x8(SWSPI_DIGIT1, cislo/10%10 | 0b1000000); 
            swspi_tx2x8(SWSPI_DIGIT0, cislo%10); 
            cislo++;
            time = milis();
            
            //printf("%ld\n", time);
        }
        //delay_ms(333);
    }
}

/*-------------------------------  Assert -----------------------------------*/
#include "__assert__.h"
