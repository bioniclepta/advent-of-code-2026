CC = gcc
CFLAGS = -Wall -Wextra -g
SRCS = main.c
OBJS = $(SRCS:.c=.o)
TARGET = day2

$(TARGET): $(OBJS)
	$(CC) $(OBJS) -o $(TARGET)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)

