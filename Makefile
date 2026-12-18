CC ?= gcc
AR ?= ar
CFLAGS ?= -std=c99 -Wall -Wextra -Wpedantic -O0 -g
CPPFLAGS ?= -Iinclude
BUILD_DIR := build
SOURCES := src/sensor_manager.c src/data_processing.c src/protocol_parser.c \
           src/configuration.c src/data_logger.c src/device_state.c \
           src/checksum.c src/diagnostics.c
OBJECTS := $(SOURCES:src/%.c=$(BUILD_DIR)/%.o)

.PHONY: all clean run
all: $(BUILD_DIR)/telemetry_demo $(BUILD_DIR)/libtelemetry.a

$(BUILD_DIR):
	mkdir -p $@

$(BUILD_DIR)/%.o: src/%.c | $(BUILD_DIR)
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/main.o: src/main.c | $(BUILD_DIR)
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/libtelemetry.a: $(OBJECTS)
	$(AR) rcs $@ $^

$(BUILD_DIR)/telemetry_demo: $(BUILD_DIR)/main.o $(BUILD_DIR)/libtelemetry.a
	$(CC) $(CFLAGS) $^ -o $@

run: all
	./$(BUILD_DIR)/telemetry_demo

clean:
	rm -rf $(BUILD_DIR)
