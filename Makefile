CC := gcc

TARGET_EXEC := esp-ubus-module
BUILD_DIR := build

SRCS := main.c \
	$(wildcard serial_wrap/*.c) \
	$(wildcard ubus_wrap/*.c)

OBJS := $(patsubst %.c,$(BUILD_DIR)/%.o,$(SRCS))

CFLAGS = -Wall -Wextra -I$(HOME)/.local/include
LDFLAGS = -L$(HOME)/.local/lib -lserialport -lubus -lubox -ljson-c

.PHONY: all clean

all: $(BUILD_DIR)/$(TARGET_EXEC)

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

$(BUILD_DIR)/$(TARGET_EXEC): $(OBJS) | $(BUILD_DIR)
	$(CC) $(OBJS) $(LDFLAGS) -o $@

$(BUILD_DIR)/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

clean:
	rm -rf $(BUILD_DIR)
