CC = gcc

CFLAGS = -Wall -Wextra
CFLAGS += $(shell pkg-config --cflags libpipewire-0.3)
LDLIBS += $(shell pkg-config --libs libpipewire-0.3)

INCLUDES = -I./include
# LIBS = -lSDL3 -ldl

TARGET = main
SRCS = main.c

all: $(TARGET)

$(TARGET): $(SRCS)
	$(CC) $(CFLAGS) $(SRCS) -o $(TARGET) $(LDLIBS)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)

.PHONY: all run clean
