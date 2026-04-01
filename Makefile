CC = gcc
CFLAGS = -O3

PROGRAM = wifi_login.c
TARGET = wifi

$(TARGET): $(PROGRAM)
	$(CC) $(CFLAGS) $(PROGRAM) -o $(TARGET)

clean:
	rm -f $(TARGET)
