/*
 * Linker script for the demo firmware running on QEMU mps2-an500.
 *
 * The AN500 model places 4 MB of SRAM at 0x00000000 (ZITI SRAM). For the
 * QEMU run we place vectors, code, data and stack in that single region.
 * The real STM32H743 target has its own linker script (flash + DTCM/AXISRAM).
 */

MEMORY
{
  RAM (rwx) : ORIGIN = 0x00000000, LENGTH = 0x00400000
}

__STACKSIZE__ = 4096;
__STACKSIZE_PROCESS__ = 0;

SECTIONS
{
  .vectors :
  {
    KEEP(*(.vectors .vectors.*))
  } > RAM

  .text :
  {
    *(.text*)
    KEEP(*(.init))
    KEEP(*(.fini))
    *(.rodata*)
    KEEP(*(.eh_frame*))
    . = ALIGN(4);
    __etext = .;
  } > RAM

  .data : AT (__etext)
  {
    __data_start__ = .;
    *(.data*)
    . = ALIGN(4);
    __data_end__ = .;
  } > RAM

  __data_load_start__ = LOADADDR(.data);

  .bss (NOLOAD) :
  {
    __bss_start__ = .;
    *(.bss*)
    *(COMMON)
    . = ALIGN(4);
    __bss_end__ = .;
  } > RAM

  .stack (NOLOAD) :
  {
    . = ALIGN(8);
    __heap_start__ = .;
    __heap_end__ = __heap_start__ + 0x8000;
    . = __heap_end__;
    __stack_start__ = .;
    . += __STACKSIZE__;
    . = ALIGN(8);
    __stack_end__ = .;
  } > RAM

  __RAM_segment_used_end__ = __stack_end__;

  /DISCARD/ :
  {
    *(.ARM.exidx*)
    *(.ARM.attributes*)
  }
}
