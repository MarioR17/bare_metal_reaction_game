# --- CONFIG ---
MCU = atmega328p
F_CPU = 16000000UL
CC = avr-gcc
OBJCOPY = avr-objcopy
CFLAGS = -mmcu=$(MCU) -DF_CPU=$(F_CPU) -Os -Wall
PORT = /dev/cu.usbmodem11301
BAUD = 115200

# --- RECIPES ---
# compile c files into object files
default:
	$(CC) $(CFLAGS) -c -o main.o main.c
	$(CC) $(CFLAGS) -o main.elf main.o
	$(OBJCOPY) -O ihex -R .eeprom main.elf main.hex

# Send hex file to Arduino
flash: default
	avrdude -F -V -c arduino -p $(MCU) -P $(PORT) -b $(BAUD) -U flash:w:main.hex

# clean up temp files
clean:
	rm *.o *.elf *.hex
