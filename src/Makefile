CC = g++
CFLAGS = -std=c++20 -Wall -Wextra -g

all: byte_tokenizer tokenizer

byte_tokenizer: byte_tokenizer.cpp
	$(CC) $(CFLAGS) -o byte_tokenizer byte_tokenizer.cpp

tokenizer: tokenizer.cpp
	$(CC) $(CFLAGS) -o tokenizer tokenizer.cpp

clean:
	rm -rf byte_tokenizer tokenizer *.dSYM
