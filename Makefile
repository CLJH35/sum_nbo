CC = gcc
CFLAGS = -Wall -Wextra -O2
TARGET = sum-nbo
SRCS = sum-nbo.c

all: $(TARGET)

$(TARGET): $(SRCS)
	$(CC) $(CFLAGS) -o $(TARGET) $(SRCS)

clean:
	rm -f $(TARGET)