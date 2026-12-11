TARGET  = firmware
BUILD   = build
CC      = arm-none-eabi-gcc
OBJCOPY = arm-none-eabi-objcopy
SIZE    = arm-none-eabi-size

CMSIS = Drivers/CMSIS
CPU   = -mcpu=cortex-m4 -mthumb -mfpu=fpv4-sp-d16 -mfloat-abi=hard

DEFS  = -DSTM32F303xC -DHSE_VALUE=8000000U
FREERTOS = FreeRTOS/Source
PORT     = $(FREERTOS)/portable/GCC/ARM_CM4F

INCS  = -I$(CMSIS)/Core/Include -I$(CMSIS)/Device/ST/STM32F3xx/Include -Isrc \
        -I$(FREERTOS)/include -I$(PORT)

CFLAGS  = $(CPU) $(DEFS) $(INCS) -O2 -g3 -Wall -ffunction-sections -fdata-sections -MMD -MP
LDFLAGS = $(CPU) -TSTM32F303xx_FLASH.ld --specs=nano.specs --specs=nosys.specs \
          -Wl,--gc-sections -Wl,-Map=$(BUILD)/$(TARGET).map

# FreeRTOS nativo: o wrapper CMSIS_RTOS_V2 (cmsis_os*.c) NAO e compilado
SRCS = $(wildcard src/*.c) \
       $(wildcard $(FREERTOS)/*.c) \
       $(PORT)/port.c \
       $(FREERTOS)/portable/MemMang/heap_4.c
ASMS = startup_stm32f303xc.s

# mantem a arvore de diretorios dentro de build/
OBJS = $(addprefix $(BUILD)/,$(SRCS:.c=.o)) $(addprefix $(BUILD)/,$(ASMS:.s=.o))

ELF = $(BUILD)/$(TARGET).elf
BIN = $(BUILD)/$(TARGET).bin

# Gravador: stlink (st-flash) ou openocd
FLASHER ?= stlink

# ---------- Alvos principais ----------
all: clean compile

compile: $(ELF) $(BIN)

flash: compile
ifeq ($(FLASHER),openocd)
	openocd -f interface/stlink.cfg -f target/stm32f3x.cfg \
	        -c "program $(ELF) verify reset exit"
else
	st-flash --reset write $(BIN) 0x08000000
endif

clean:
	rm -rf $(BUILD)

# ---------- Regras de build ----------
$(BUILD)/%.o: %.c
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD)/%.o: %.s
	@mkdir -p $(@D)
	$(CC) $(CPU) -x assembler-with-cpp -c $< -o $@

$(ELF): $(OBJS)
	$(CC) $(OBJS) $(LDFLAGS) -o $@
	$(SIZE) $@

$(BIN): $(ELF)
	$(OBJCOPY) -O binary $< $@

-include $(OBJS:.o=.d)
.PHONY: all compile flash clean
