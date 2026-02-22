CC = gcc
CFLAGS = -I includes -Wall
src = $(wildcard src/*.c)
TARGET = GESTION_BANCAIRES
OUTPUT_DIR=build
all:
	$(CC) $(CFLAGS) $(src) -o $(OUTPUT_DIR)/$(TARGET)
clean:
	rm -f $(OUTPUT_DIR)/$(TARGET)

run:
	./$(OUTPUT_DIR)/$(TARGET)