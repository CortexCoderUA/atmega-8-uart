# Налаштування мікроконтролера за замовчуванням
MCU ?= atmega8
F_CPU ?= 8000000UL

# Інструменти
CC = avr-gcc
AR = avr-ar
RANLIB = avr-ranlib

# Флаги компіляції
CFLAGS = -mmcu=$(MCU) -DF_CPU=$(F_CPU) -Os -Wall -I.

# Файли
LIB_NAME = libuart.a
SRC = uart.c
OBJ = $(SRC:.c=.o)

.PHONY: all clean

# Основна ціль - збірка статичної бібліотеки
all: $(LIB_NAME)

$(LIB_NAME): $(OBJ)
	$(AR) rcs $@ $^
	$(RANLIB) $@

%.o: %.c uart.h
	$(CC) $(CFLAGS) -c $< -o $@

# Очищення
clean:
	rm -f $(OBJ) $(LIB_NAME)
