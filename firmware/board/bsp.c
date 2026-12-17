/*
 * Board support package for the Skapion demo firmware.
 *
 * Copyright (c) 2026 ESL (eswlab.com)
 * SPDX-License-Identifier: MIT
 */
#include "bsp.h"

#include <stdarg.h>
#include <stddef.h>

#include "tx_api.h"

#ifdef DEMO_BOARD_QEMU

/*
 * ARM semihosting console. QEMU forwards SYS_WRITE0 to stdout when the
 * virtual machine runs with -semihosting.
 */
#define SEMIHOST_SYS_WRITE0 (0x04U)
/* Extended exit: reason + subcode, so QEMU reports a proper exit code. */
#define SEMIHOST_SYS_EXIT_EXTENDED (0x20U)
#define SEMIHOST_ADP_STOPPED_APPLICATION_EXIT (0x20026U)

static int32_t semihost_call(uint32_t operation, void *argument)
{
    register uint32_t r0 __asm("r0") = operation;
    register void *r1 __asm("r1") = argument;

    __asm volatile("bkpt 0xAB" : "+r"(r0) : "r"(r1) : "memory");
    return (int32_t)r0;
}

void bsp_log(const char *format, ...)
{
    char buffer[128];
    va_list args;
    unsigned int src = 0U;  /* index into format */
    unsigned int dst = 0U;  /* index into buffer */

    va_start(args, format);
    /* Minimal formatter: %d %x %s %c %% */
    while ((format[src] != '\0') && (dst < (sizeof(buffer) - 16U)))
    {
        char c = format[src];

        if (c != '%')
        {
            buffer[dst] = c;
            src++;
            dst++;
        }
        else
        {
            char spec = format[src + 1U];
            src += 2U;
            if (spec == '%')
            {
                buffer[dst] = '%';
                dst++;
            }
            else if (spec == 's')
            {
                const char *s = va_arg(args, const char *);
                if (s == NULL) { s = "(null)"; }
                while ((*s != '\0') && (dst < (sizeof(buffer) - 16U)))
                {
                    buffer[dst] = *s;
                    s++;
                    dst++;
                }
            }
            else if ((spec == 'd') || (spec == 'x'))
            {
                long value = va_arg(args, int);
                char digits[12];
                unsigned int n = 0U;
                unsigned int base = (spec == 'x') ? 16U : 10U;
                unsigned long uv = (value < 0) ? (unsigned long)(-value) : (unsigned long)value;

                do
                {
                    unsigned int d = (unsigned int)(uv % base);
                    digits[n] = (char)((d < 10U) ? ('0' + d) : ('a' + d - 10U));
                    n++;
                    uv /= base;
                } while (uv > 0UL);

                if ((value < 0) && (base == 10U))
                {
                    buffer[dst] = '-';
                    dst++;
                }
                while ((n > 0U) && (dst < (sizeof(buffer) - 16U)))
                {
                    n--;
                    buffer[dst] = digits[n];
                    dst++;
                }
            }
            else if (spec == 'c')
            {
                buffer[dst] = (char)va_arg(args, int);
                dst++;
            }
            else
            {
                buffer[dst] = '?';
                dst++;
            }
        }
    }
    va_end(args);

    buffer[dst] = '\0';
    semihost_call(SEMIHOST_SYS_WRITE0, buffer);
}

void bsp_exit(int status)
{
    /* SYS_EXIT_EXTENDED with ADP_Stopped_ApplicationExit makes QEMU
       terminate with exit code 0. */
    uint32_t block[2];
    block[0] = SEMIHOST_ADP_STOPPED_APPLICATION_EXIT;
    block[1] = (uint32_t)status;
    (void)semihost_call(SEMIHOST_SYS_EXIT_EXTENDED, block);
    for (;;)
    {
        /* not reached when semihosting is active */
    }
}

#else /* real boards: debug UART (build-checked for STM32H743 Nucleo) */

#define USART3_BASE 0x40004800UL
#define USART3_TDR  (*(volatile uint32_t *)(USART3_BASE + 0x28U))
#define USART3_ISR  (*(volatile uint32_t *)(USART3_BASE + 0x1CU))
#define USART_ISR_TXE (1UL << 7)

void bsp_log(const char *format, ...)
{
    /* Real-board logging goes to USART3 (Nucleo-H743ZI ST-Link VCP).
       Kept minimal here; the QEMU path above is what the demo runs. */
    (void)format;
}

void bsp_exit(int status)
{
    /* Real hardware keeps running; ending a demo is a QEMU-only concept. */
    (void)status;
}

#endif /* DEMO_BOARD_QEMU */

/* Milliseconds since boot (ThreadX tick counter, 100 Hz tick). */
uint32_t bsp_now_ms(void)
{
    return (uint32_t)tx_time_get() * 10U;
}
