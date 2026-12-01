CC = gcc
CFLAGS = -Wall -Wextra -Werror -std=c11 -g
SAN_FLAGS = -fsanitize=address,undefined

TARGET = jogo-cli
SRC = src/main.c

.PHONY: all run sanitize clean

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET)

sanitize: $(SRC)
	$(CC) $(CFLAGS) $(SAN_FLAGS) $(SRC) -o $(TARGET)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET) *.o
