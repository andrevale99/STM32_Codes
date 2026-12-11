#ifndef TIM17_DELAY_H
#define TIM17_DELAY_H

#include <stdint.h>

/*
 * Delay bloqueante (busy-wait) por hardware usando o TIM17.
 * Independe do FreeRTOS: funciona antes do vTaskStartScheduler() e
 * nao usa o SysTick (que fica reservado para o tick do kernel).
 *
 * O TIM17 conta a 1 MHz (1 tick = 1 us), em modo livre ate 0xFFFF.
 */
void tim17_delay_init(void);
void tim17_delay_us(uint16_t us);
void tim17_delay_ms(uint32_t ms);

#endif /* TIM17_DELAY_H */
