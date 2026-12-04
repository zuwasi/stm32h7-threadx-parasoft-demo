/*
 * Linker script for the real STM32H743 Nucleo target (reference build).
 * Code runs from flash at 0x08000000, data in DTCM + AXISRAM.
 */

MEMORY
{
  FLASH (rx)  : ORIGIN = 0x08000000, LENGTH = 2048K
  DTCM  (rwx) : ORIGIN = 0x20000000, LENGTH = 128K
  SRAM  (rwx) : ORIGIN = 0x24000000, LENGTH = 512K
}

__STACKSIZE__ = 4096;
__STACKSIZE_PROCESS__ = 0;

SECTIONS
{
  .vectors : { KEEP(*(.vectors .vectors.*)) } > FLASH

  .text :
  {
    *(.text*)
    KEEP(*(.init))
    KEEP(*(.fini))
    *(.rodata*)
    KEEP(*(.eh_frame*))
    . = ALIGN(4);
    __etext = .;
  } > FLASH

  .data : AT (__etext)
  {
    __data_start__ = .;
    *(.data*)
    . = ALIGN(4);
    __data_end__ = .;
  } > DTCM

  __data_load_start__ = LOADADDR(.data);

  .bss (NOLOAD) :
  {
    __bss_start__ = .;
    *(.bss*)
    *(COMMON)
    . = ALIGN(4);
    __bss_end__ = .;
  } > DTCM

  .stack (NOLOAD) :
  {
    . = ALIGN(8);
    __heap_start__ = .;
    __heap_end__ = __heap_start__ + 0x4000;
    . = __heap_end__;
    __stack_start__ = .;
    . += __STACKSIZE__;
    . = ALIGN(8);
    __stack_end__ = .;
  } > DTCM

  __RAM_segment_used_end__ = __stack_end__;

  /DISCARD/ :
  {
    *(.ARM.exidx*)
    *(.ARM.attributes*)
  }
}
