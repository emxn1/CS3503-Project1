CC = gcc
CFLAGS = -Wall -Wextra -O2 -std=c11
LDFLAGS = 

SRC = src/bitops.c src/board.c src/game.c src/main.c
OBJ = $(SRC:.c=.o)
BIN = bitcheckers

all: $(BIN)

$(BIN): $(OBJ)
	$(CC) $(CFLAGS) -o $@ $(OBJ) $(LDFLAGS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

run: $(BIN)
	./$(BIN)

clean:
	rm -f $(OBJ) $(BIN)
