###################################################################
# TOOLCHAIN CONFIGURATION
###################################################################

CC = avr-gcc
OBJCOPY = avr-objcopy

###################################################################
# COMPILER OPTIONS/CONFIGURATION
###################################################################

MCU = atmega328p
F_CPU = 16000000UL
COMPILER_OPTIONS = -mmcu=$(MCU) -g -Wall -Os -DF_CPU=$(F_CPU)

##################################################################
# SOURCES
##################################################################

OUTPUT_DIR = bin
TARGET = $(OUTPUT_DIR)/image.hex

SOURCE_DIR = src
SOURCES = $(wildcard $(SOURCE_DIR)/*.c)

all: $(TARGET)

$(TARGET): $(SOURCES)
	mkdir -p $(OUTPUT_DIR)
	$(CC) $(COMPILER_OPTIONS) -o $(OUTPUT_DIR)/image.elf $^
	$(OBJCOPY) -O ihex -R .eeprom $(OUTPUT_DIR)/image.elf $@

.PHONY: clean
clean:
	rm -rf $(OUTPUT_DIR)

.PHONY: compile_commands
compile_commands:
	bear -- make
