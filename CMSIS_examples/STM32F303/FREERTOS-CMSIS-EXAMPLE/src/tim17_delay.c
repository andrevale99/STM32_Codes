#include "stm32f3xx.h"
#include "tim17_delay.h"

/* Clock que chega no TIM17 (barramento APB2).
 * Se o prescaler do APB2 for diferente de 1, o clock do timer e 2x PCLK2. */
static uint32_t tim17_clock_hz(void)
{
    uint32_t ppre2 = (RCC->CFGR & RCC_CFGR_PPRE2_Msk) >> RCC_CFGR_PPRE2_Pos;

    if (ppre2 < 4U) {
        return SystemCoreClock;                     /* APB2 = HCLK / 1 */
    }

    uint32_t div = 1U << (ppre2 - 3U);              /* 4->/2, 5->/4, 6->/8, 7->/16 */
    return (SystemCoreClock / div) * 2U;
}

void tim17_delay_init(void)
{
    RCC->APB2ENR |= RCC_APB2ENR_TIM17EN;
    (void)RCC->APB2ENR;                             /* atraso para o clock estabilizar */

    TIM17->CR1  = 0;                                /* contador parado, upcounting */
    TIM17->PSC  = (tim17_clock_hz() / 1000000U) - 1U;   /* 1 tick = 1 us */
    TIM17->ARR  = 0xFFFFU;                          /* contagem livre de 16 bits */
    TIM17->CNT  = 0;
    TIM17->EGR  = TIM_EGR_UG;                       /* carrega o PSC imediatamente */
    TIM17->SR   = 0;                                /* limpa o UIF gerado pelo UG */
    TIM17->CR1 |= TIM_CR1_CEN;                      /* liga o contador */
}

void tim17_delay_us(uint16_t us)
{
    uint16_t start = (uint16_t)TIM17->CNT;

    /* subtracao em 16 bits trata o overflow do contador */
    while ((uint16_t)((uint16_t)TIM17->CNT - start) < us) { }
}

void tim17_delay_ms(uint32_t ms)
{
    while (ms--) {
        tim17_delay_us(1000U);
    }
}
