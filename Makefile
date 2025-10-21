CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -g
LDFLAGS = -lm -lpthread

SRC_DIR = src
SRCS = $(wildcard $(SRC_DIR)/*.c)
OBJS = $(SRCS:.c=.o)
TARGET = hw4-Devilbull

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

%.o: %.c
	$(CC) $(CFLAGS) -c -o $@ $<

clean:
	rm -f $(SRC_DIR)/*.o $(TARGET)

rebuild: clean all

run: $(TARGET)
	./$(TARGET)
