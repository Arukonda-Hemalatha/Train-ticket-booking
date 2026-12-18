CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -g
TARGET = myirctc
SOURCES = main.c auth.c train.c booking.c

all: $(TARGET)

$(TARGET): $(SOURCES)
	$(CC) $(CFLAGS) $(SOURCES) -o $(TARGET)

clean:
	rm -f $(TARGET) *.o

run: $(TARGET)
	./$(TARGET)
