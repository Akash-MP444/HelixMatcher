CC=gcc
CFLAGS=-Iinclude

SRC=$(wildcard src/*.c)
OUT=gene

all:
	$(CC) $(SRC) $(CFLAGS) -o $(OUT)

run: all
	./$(OUT)

clean:
	rm -f $(OUT)
