#include "stm32f10x_usart.h"
#include "stm32f10x_gpio.h"
#include "stm32f10x_rcc.h"
#include "stm32f10x.h"
#include "watchpoint.h"

#ifndef TPIU
#define TPIU_ACPR    (*((volatile uint32_t *)0xE0040010))
#define TPIU_SPPR    (*((volatile uint32_t *)0xE00400F0))
#define TPIU_FFCR    (*((volatile uint32_t *)0xE0040304))
#endif

void swo_init()
{
    /* Debug trace clock */
    CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;

    for (volatile int i = 0; i < 1000; i++) {
        __NOP();
    }

    /* Trace clock */
    DBGMCU->CR |= DBGMCU_CR_TRACE_IOEN;

    /* Enable GPIOB clock and AF(for JTAG-SWO switch) */
    RCC->APB2ENR |= RCC_APB2Periph_GPIOB | RCC_APB2ENR_AFIOEN;

    /* JTAG->SWO */
    AFIO->MAPR = (AFIO->MAPR & ~AFIO_MAPR_SWJ_CFG) | AFIO_MAPR_SWJ_CFG_JTAGDISABLE;

    /* TPIU UART (NRZ) */
    TPIU_SPPR = 0x00000002; // NRZ UART protocol
    TPIU_ACPR = 624; // Cpu clock speed / baud rate - 1
    TPIU_FFCR = 0x00000100; // Disable formatter

    //Enable ITM and enable port 0
    ITM->LAR = 0xC5ACCE55;
    ITM->TCR = (1U << ITM_TCR_ATBID_Pos) | // TraceBusID
               ITM_TCR_DWTENA_Msk |             // Enable DWT forward
               ITM_TCR_SYNCENA_Msk |            // Sync packet
               ITM_TCR_ITMENA_Msk;              // Enable ITM
    ITM->TPR = 0x00000000;   // non-privilege access 
    ITM->TER = 0x00000001;   // port0 output
}


void swo_sendchar(char c) {
    if ((ITM->TCR & ITM_TCR_ITMENA_Msk) && (ITM->TER & 1UL)) {
        while (ITM->PORT[0].u32 == 0) {
            __NOP();
        }
        ITM->PORT[0].u8 = (uint8_t)c;
    }
}


void swo_dwt()
{
    // SLEEPEVTENA EXCTRCENA CYCCNTENA SYNCTAP[01] 
    DWT_CTRL |= 0x90401;
}
