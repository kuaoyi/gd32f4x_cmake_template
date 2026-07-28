#include "gd32f4xx.h"
#include "systick.h"
#include <stdio.h>
#include "main.h"
#include "gd32f4xx_gpio.h"

static void delay_ms(uint32_t ms)
{
    for (uint32_t i = 0; i < ms * 8000; i++) {
        __NOP();
    }
}

int main(void)
{
    /* enable GPIOC clock */
    rcu_periph_clock_enable(RCU_GPIOC);

    /* PC13: push-pull output, 50MHz */
    gpio_mode_set(GPIOC, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, GPIO_PIN_13);
    gpio_output_options_set(GPIOC, GPIO_OTYPE_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_13);

    while (1) {
        gpio_bit_reset(GPIOC, GPIO_PIN_13); /* LED on  (active low) */
        delay_ms(500);
        gpio_bit_set(GPIOC, GPIO_PIN_13);   /* LED off */
        delay_ms(500);
    }
}