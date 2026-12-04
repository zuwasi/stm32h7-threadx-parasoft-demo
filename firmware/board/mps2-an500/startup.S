/*
 * Startup code for the demo firmware on the QEMU mps2-an500 board
 * (ARM Cortex-M7).
 *
 * Derived from the ThreadX Cortex-M7/GNU port example build
 * (Eclipse ThreadX, SPDX-License-Identifier: MIT).
 */

  .global reset_handler

  .global __tx_NMIHandler
  .global __tx_BadHandler
  .global __tx_SVCallHandler
  .global __tx_DBGHandler
  .global __tx_PendSVHandler
  .global __tx_SysTickHandler

  .syntax unified
  .section .vectors, "ax"
  .code 16
  .align 0
  .global _vectors

_vectors:
  .word __stack_end__
  .word reset_handler
  .word __tx_NMIHandler        /* NMI                */
  .word __tx_HardfaultHandler  /* HardFault          */
  .word __tx_BadHandler        /* MemManage          */
  .word __tx_BadHandler        /* BusFault           */
  .word __tx_BadHandler        /* UsageFault         */
  .word 0                      /* Reserved           */
  .word 0                      /* Reserved           */
  .word 0                      /* Reserved           */
  .word 0                      /* Reserved           */
  .word __tx_SVCallHandler     /* SVC: scheduler     */
  .word __tx_DBGHandler        /* Debug monitor      */
  .word 0                      /* Reserved           */
  .word __tx_PendSVHandler     /* PendSV: scheduler  */
  .word __tx_SysTickHandler    /* SysTick: timer     */

  /* External interrupts 0..31 go to the generic handler. */
  .rept 32
  .word __tx_BadHandler
  .endr

  .section .init, "ax"
  .thumb_func
reset_handler:
  b _start

  .syntax unified
  .section .init, "ax"
  .code 16
  .align 2
  .thumb_func

  .global _start
_start:
  CPSID   i

  /* Enable the FPU (CP10/CP11) before any float instruction runs. */
  ldr r0, =0xE000ED88
  ldr r1, [r0]
  ldr r2, =0x00F00000
  orr r1, r1, r2
  str r1, [r0]
  dsb
  isb

  ldr r1, =__stack_end__
  mov sp, r1

  /* Copy initialised data into RAM. */
  ldr r0, =__data_load_start__
  ldr r1, =__data_start__
  ldr r2, =__data_end__
  bl crt0_memory_copy

  /* Zero bss. */
  ldr r0, =__bss_start__
  ldr r1, =__bss_end__
  mov r2, #0
  bl crt0_memory_set

  /* Set up the call frame for main(). */
  mov r0, #0
  mov lr, r0
  mov r12, sp

start:
  mov r0, #0
  mov r1, #0
  ldr r2, =main
  blx r2
crt0_exit_loop:
  b crt0_exit_loop

crt0_memory_copy:
  cmp r0, r1
  beq memory_copy_done
memory_copy_loop:
  ldrb r3, [r0]
  add r0, r0, #1
  strb r3, [r1]
  add r1, r1, #1
  cmp r1, r2
  bne memory_copy_loop
memory_copy_done:
  bx lr

crt0_memory_set:
  cmp r0, r1
  beq memory_set_done
  strb r2, [r0]
  add r0, r0, #1
  b crt0_memory_set
memory_set_done:
  bx lr

  /* Keep stack/heap sections out of the ELF file. */
  .section .stack, "wa", %nobits
  .section .heap, "wa", %nobits
