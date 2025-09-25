#pragma once

#include "ws2812.pio.h"

static inline void neopixel_put_grb(uint32_t pixel_grb) {
  pio_sm_put_blocking(pio1, 1, pixel_grb << 8u);
}

static inline uint32_t urgb_u32(uint8_t r, uint8_t g, uint8_t b) {
  return ((uint32_t)(r) << 8) |
         ((uint32_t)(g) << 16) |
         (uint32_t)(b);
}

static inline void neopixel_init()
{
    // power io pin
    gpio_init(PICO_DEFAULT_WS2812_POWER_PIN);
    gpio_set_dir(PICO_DEFAULT_WS2812_POWER_PIN, GPIO_OUT);
    gpio_put(PICO_DEFAULT_WS2812_POWER_PIN, 1); 

    
    uint offset = pio_add_program(PICO_DEFAULT_WS2812_PIO, &ws2812_program);

    ws2812_program_init(PICO_DEFAULT_WS2812_PIO, PICO_DEFAULT_WS2812_SM, offset, PICO_DEFAULT_WS2812_PIN, 800000, true);
}
