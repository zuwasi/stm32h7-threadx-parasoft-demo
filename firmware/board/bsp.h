/*
 * Board support package interface for the Skapion demo firmware.
 *
 * Copyright (c) 2026 ESL (eswlab.com)
 * SPDX-License-Identifier: MIT
 */
#ifndef DEMO_BSP_H
#define DEMO_BSP_H

#include <stdint.h>

/*
 * Emit a log line to the console. On the QEMU target this goes out through
 * the ARM semihosting console; on real boards it goes to a debug UART.
 * The formatter supports %d, %x, %s, %c and %% only, and never allocates.
 */
void bsp_log(const char *format, ...);

/* Milliseconds since boot (ThreadX tick counter, 100 Hz tick). */
uint32_t bsp_now_ms(void);

#endif /* DEMO_BSP_H */
