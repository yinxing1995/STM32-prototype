#include "watchpoint.h"
#include "stm32f10x.h"

void debug_dwt_init(void)
{
    DWT_FUNCTION_0 = 0x0;

    /* Unlock access to debug halt control status register */
    CoreDebug->DHCSR = (0xa05f) << 16;

    /* Disable halt debug */
    CoreDebug->DHCSR &= ~CoreDebug_DHCSR_C_DEBUGEN_Msk;

    /* Priority */
    SCB->SHP[8] = 0x11;

    /* Enable debug monitor exception */
    CoreDebug->DEMCR |= CoreDebug_DEMCR_MON_EN_Msk | CoreDebug_DEMCR_TRCENA_Msk;

    __asm("isb 0");
}

void debug_dwt_set(void *addr)
{
    DWT_COMP_0 = (uint32_t)addr;
    DWT_MASK_0 = 0;
    
    /* Daddr RW */
    DWT_FUNCTION_0 |= 0x000000007;

    __asm("isb 0");
}