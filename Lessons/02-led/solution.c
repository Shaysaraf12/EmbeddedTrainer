#include "gpio.h"

#define LED_PIN 5

// Make the LED pin an output (MODER = 01)
void led_init(void)
{
    GPIOA->MODER &= ~(3u << (LED_PIN * 2));
    GPIOA->MODER |= (1u << (LED_PIN * 2));
}

// Turn the LED on
void led_on(void)
{
    GPIOA->ODR |= (1u << LED_PIN);
}

// Turn the LED off
void led_off(void)
{
    GPIOA->ODR &= ~(1u << LED_PIN);
}

// Flip the LED
void led_toggle(void)
{
    GPIOA->ODR ^= (1u << LED_PIN);
}
