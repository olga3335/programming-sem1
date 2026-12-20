CC := gcc
CFLAGS := -std=c11 -Wall -Wextra -Iinclude
BUILD_DIR := build
SRCS := $(wildcard src/*.c)
OBJS := $(patsubst src/%.c,$(BUILD_DIR)/%.o,$(SRCS))
TARGET := devicedb

.PHONY: all debug sats6 clean

all: $(TARGET)

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

$(BUILD_DIR)/%.o: src/%.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) $^ -o $@

debug: CFLAGS += -DDEBUG -g -O0
debug: clean all

sats6: CFLAGS += -DMIN_SATS=6
sats6: clean all

clean:
	rm -rf $(BUILD_DIR) $(TARGET) $(TARGET).exe database.bin
