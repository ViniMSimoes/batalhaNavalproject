CC = gcc
CFLAGS = -Wall -Wextra -O2 -std=c99
SRCS = main.c ui.c board.c ai.c game.c
OBJS = $(SRCS:.c=.o)
TARGET = batalha_naval.exe

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	del /f /q $(OBJS) $(TARGET) 2>nul || rm -f $(OBJS) $(TARGET)

run: $(TARGET)
	./$(TARGET)

.PHONY: all clean run
