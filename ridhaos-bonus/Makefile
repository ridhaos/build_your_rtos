# MCUXpresso SDK 26.12.00 - LPCXpresso55S69 - ARM GCC
SDK_ROOT ?= ../SDK_26_12_00_LPCXpresso55S69/mcuxsdk
EXAMPLES_ROOT ?= $(SDK_ROOT)/examples/_boards
CMSIS_ROOT ?= $(SDK_ROOT)/arch/arm/CMSIS

CROSS_COMPILE ?= arm-none-eabi-
CC := $(CROSS_COMPILE)gcc
OBJCOPY := $(CROSS_COMPILE)objcopy
SIZE := $(CROSS_COMPILE)size

BOARD := $(EXAMPLES_ROOT)/lpcxpresso55s69
DEVICE := $(SDK_ROOT)/devices/LPC/LPC5500/LPC55S69
DRV := $(SDK_ROOT)/drivers
EXAMPLE := $(BOARD)/demo_apps/hello_world

CPU_FLAGS := -mcpu=cortex-m33 -mthumb -mfloat-abi=soft
DEFINES := -DCPU_LPC55S69JBD100_cm33_core0 -DMCUXPRESSO_SDK -DNDEBUG
PERIPH := $(SDK_ROOT)/devices/LPC/LPC5500/periph
INCLUDES := -Iinclude -I$(BOARD) -I$(DEVICE) -I$(DEVICE)/drivers \
 -I$(DRV)/common -I$(DRV)/flexcomm -I$(DRV)/flexcomm/usart \
 -I$(DRV)/lpc_gpio -I$(DRV)/lpc_iocon -I$(EXAMPLE) \
 -I$(CMSIS_ROOT)/Core/Include -I$(PERIPH)
CFLAGS := $(CPU_FLAGS) $(DEFINES) $(INCLUDES) -std=gnu11 -O1 -g3 \
 -ffreestanding -fno-builtin -ffunction-sections -fdata-sections -fno-common \
 -Wall -Wextra $(EXTRA_CFLAGS)
OUR_C := kernel/os.c kernel/task.c kernel/scheduler.c kernel/sync.c \
 arch/cortex_m/critical.c arch/cortex_m/systick.c arch/lpc55s69/board_io.c app/main.c
SDK_C := $(DEVICE)/system_LPC55S69_cm33_core0.c \
 $(DEVICE)/drivers/fsl_clock.c $(DEVICE)/drivers/fsl_power.c \
 $(DEVICE)/drivers/fsl_reset.c $(DRV)/common/fsl_common.c \
 $(DRV)/common/fsl_common_arm.c $(DRV)/flexcomm/fsl_flexcomm.c \
 $(DRV)/flexcomm/usart/fsl_usart.c $(DRV)/lpc_gpio/fsl_gpio.c \
 $(BOARD)/clock_config.c $(EXAMPLE)/pin_mux.c
STARTUP := $(DEVICE)/gcc/startup_LPC55S69_cm33_core0.S
LINKER := $(DEVICE)/gcc/LPC55S69_cm33_core0_flash.ld
SOURCES := $(OUR_C) $(SDK_C)
# SDK files have distinct basenames. Place objects by basename in build/.
OBJECTS := $(addprefix build/,$(notdir $(SOURCES:.c=.o))) build/context.o build/startup.o
VPATH := $(sort $(dir $(SOURCES)))

.PHONY: all clean size
all: build/rtos.elf build/rtos.bin

build/%.o: %.c
	@mkdir -p build
	$(CC) $(CFLAGS) -c $< -o $@

build/context.o: arch/cortex_m/context.S
	@mkdir -p build
	$(CC) $(CPU_FLAGS) -g3 -c $< -o $@

build/startup.o: $(STARTUP)
	@mkdir -p build
	$(CC) $(CPU_FLAGS) -g3 -D__STARTUP_CLEAR_BSS -D__START=main -c $< -o $@

build/rtos.elf: $(OBJECTS) $(LINKER)
	$(CC) $(CPU_FLAGS) -nostartfiles -nostdlib -T$(LINKER) \
	-Wl,--gc-sections,-Map=build/rtos.map -Wl,--defsym=__stack_size__=0x1000 \
	$(OBJECTS) $(EXTRA_LDFLAGS) -Wl,--start-group -lc -lgcc -lnosys -Wl,--end-group -o $@
	$(SIZE) $@

build/rtos.bin: build/rtos.elf
	$(OBJCOPY) -O binary $< $@

size: build/rtos.elf
	$(SIZE) $<

clean:
	rm -rf build
