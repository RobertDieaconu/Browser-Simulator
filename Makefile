# /*DIEACONU ROBERT CRISTIAN - 324 CD*/

CC = gcc
CFLAGS = -Wall -Wextra -Iinclude
SRCS = src/main.c src/page.c src/tab.c src/browser.c
OBJS = $(SRCS:.c=.o)
TARGET = tema1

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^

clean:
	rm -f $(OBJS) $(TARGET)