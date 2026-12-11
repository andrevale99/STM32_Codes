#include "stm32f3xx.h"
#include "FreeRTOS.h"
#include "task.h"
#include "tim17_delay.h"

/* LEDs da STM32F3 Discovery (STM32F303VCT6): PE8..PE15, ativos em nivel alto */
#define LED_PORT        GPIOE
#define LED_RTOS_PIN    9U      /* LD3 (vermelho): pisca com vTaskDelay()   */
#define LED_TIM17_PIN   8U      /* LD4 (azul):     pisca com delay do TIM17 */
#define LED_CLK_EN      RCC_AHBENR_GPIOEEN

static void led_pin_init(uint32_t pin)
{
    LED_PORT->MODER   &= ~(3U << (pin * 2U));
    LED_PORT->MODER   |=  (1U << (pin * 2U));       /* saida */
    LED_PORT->OTYPER  &= ~(1U << pin);              /* push-pull */
    LED_PORT->OSPEEDR &= ~(3U << (pin * 2U));       /* baixa velocidade */
    LED_PORT->PUPDR   &= ~(3U << (pin * 2U));       /* sem pull */
    LED_PORT->BSRR     =  (1U << (pin + 16U));      /* comeca apagado */
}

static void led_init(void)
{
    RCC->AHBENR |= LED_CLK_EN;
    (void)RCC->AHBENR;                              /* atraso para o clock estabilizar */

    led_pin_init(LED_RTOS_PIN);
    led_pin_init(LED_TIM17_PIN);
}

/* Pisca usando o delay do FreeRTOS: a task fica bloqueada e libera a CPU. */
static void vBlinkRtosTask(void *pvParameters)
{
    (void)pvParameters;

    for (;;) {
        LED_PORT->ODR ^= (1U << LED_RTOS_PIN);
        vTaskDelay(pdMS_TO_TICKS(500));
    }
}

/* Pisca usando o delay por hardware do TIM17 (busy-wait, nao libera a CPU).
 * Por isso roda com prioridade menor: a task do vTaskDelay() a preempta. */
static void vBlinkTim17Task(void *pvParameters)
{
    (void)pvParameters;

    for (;;) {
        LED_PORT->ODR ^= (1U << LED_TIM17_PIN);
        tim17_delay_ms(250);
    }
}

int main(void)
{
    SystemCoreClockUpdate();    /* HSI 8 MHz (configurado pelo SystemInit) */

    /* FreeRTOS exige todos os bits de prioridade como preempcao */
    NVIC_SetPriorityGrouping(0U);

    led_init();
    tim17_delay_init();

    xTaskCreate(vBlinkRtosTask,  "blink_rtos",  configMINIMAL_STACK_SIZE, NULL,
                tskIDLE_PRIORITY + 2, NULL);
    xTaskCreate(vBlinkTim17Task, "blink_tim17", configMINIMAL_STACK_SIZE, NULL,
                tskIDLE_PRIORITY + 1, NULL);

    vTaskStartScheduler();      /* nao retorna */

    for (;;) { }                /* so chega aqui se faltar heap */
}
