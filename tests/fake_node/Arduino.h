// Just enough of Arduino and FreeRTOS to run the sketch on a computer. Time passes only in delays.
#pragma once
#include <math.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

enum { INPUT, D0 = 0, D6 = 6, D7 = 7 };
typedef uint32_t TickType_t;
#define configTICK_RATE_HZ 1024
extern double fakeMs;
inline uint32_t millis() { return static_cast<uint32_t>(fakeMs); }
inline void delay(uint32_t ms) { fakeMs += ms; }
inline TickType_t xTaskGetTickCount() { return static_cast<TickType_t>(fakeMs * 1.024 + 0.001); }
inline void vTaskDelayUntil(TickType_t* wake, TickType_t ticks) { *wake += ticks; fakeMs = *wake / 1.024; }
inline void pinMode(int, int) {}
