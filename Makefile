# Makefile for the Skapion demo firmware.
#
# Targets:
#   make qemu      - build the firmware for QEMU mps2-an500 (Cortex-M7)
#   make stm32h743 - build the reference firmware for the real STM32H743
#   make run       - run the QEMU build
#   make clean
#
# Requires arm-none-eabi-gcc on PATH (xPack GNU Arm Embedded or equivalent).
# Fall back to the local xPack install when it is not on PATH (WSL demo machine).
ifeq ($(shell command -v arm-none-eabi-gcc 2>/dev/null),)
  XPACK_BIN := $(firstword $(wildcard $(HOME)/tmp/armgcc/xpack-arm-none-eabi-gcc-*/bin))
  ifneq ($(XPACK_BIN),)
    export PATH := $(XPACK_BIN):$(PATH)
  endif
endif

TOOLCHAIN ?= arm-none-eabi-
CC      := $(TOOLCHAIN)gcc
SIZE    := $(TOOLCHAIN)size

CPUFLAGS := -mcpu=cortex-m7 -mfloat-abi=hard -mfpu=fpv5-d16 -mthumb
CFLAGS   := $(CPUFLAGS) -std=c11 -g3 -O1 -Wall -Wextra -ffreestanding \
            -fno-builtin -ffunction-sections -fdata-sections
LDFLAGS  := $(CPUFLAGS) -nostartfiles -Wl,--gc-sections \
            -Wl,-Map,$(BUILD)/firmware.map -Wl,--cref

TX_DIR    := firmware/threadx
APP_DIR   := firmware/app
BOARD_DIR := firmware/board

TX_SRC := $(wildcard $(TX_DIR)/src/*.c)
PORT_SRC := $(wildcard $(TX_DIR)/ports/cortex_m7/gnu/src/*.S)
APP_SRC := $(wildcard $(APP_DIR)/*.c)

FIRMWARE_OBJS := \
    $(patsubst %.c,$(BUILD)/%.o,$(TX_SRC)) \
    $(patsubst %.S,$(BUILD)/%.o,$(PORT_SRC)) \
    $(BUILD)/$(BOARD_DIR)/$(BOARD)/startup.o \
    $(BUILD)/$(BOARD_DIR)/$(BOARD)/tx_initialize_low_level.o \
    $(BUILD)/$(BOARD_DIR)/bsp.o \
    $(patsubst %.c,$(BUILD)/%.o,$(APP_SRC))

qemu:
	$(MAKE) BOARD=mps2-an500 BUILD=build/qemu \
	        CFLAGS_EXTRA=-DDEMO_BOARD_QEMU=1 \
	        LDSCRIPT=$(BOARD_DIR)/mps2-an500/linker.ld firmware

stm32h743:
	$(MAKE) BOARD=stm32h743-nucleo BUILD=build/stm32h743 \
	        CFLAGS_EXTRA=-DDEMO_BOARD_STM32H743=1 \
	        LDSCRIPT=$(BOARD_DIR)/stm32h743-nucleo/linker.ld firmware

firmware: CFLAGS += $(CFLAGS_EXTRA)
firmware: LDFLAGS += -T$(LDSCRIPT) -ereset_handler
firmware: $(BUILD)/firmware.elf

$(BUILD)/firmware.elf: $(FIRMWARE_OBJS) Makefile
	$(CC) $(LDFLAGS) -o $@ $(FIRMWARE_OBJS) --specs=nosys.specs
	$(SIZE) $@

$(BUILD)/%.o: %.c
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) -I$(TX_DIR)/inc -I$(TX_DIR)/ports/cortex_m7/gnu/inc \
	      -I$(APP_DIR) -I$(BOARD_DIR) -c $< -o $@

$(BUILD)/%.o: %.S
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) -I$(TX_DIR)/inc -I$(TX_DIR)/ports/cortex_m7/gnu/inc \
	      -I$(APP_DIR) -I$(BOARD_DIR) -c $< -o $@

run: qemu
	qemu-system-arm -M mps2-an500 -cpu cortex-m7 -nographic \
	    -kernel build/qemu/firmware.elf -semihosting

clean:
	rm -rf build
