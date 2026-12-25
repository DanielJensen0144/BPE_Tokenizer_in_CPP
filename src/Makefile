CC = g++
CFLAGS = -std=c++20 -Wall -Wextra -g -O2

all: byte_tokenizer bpe_tokenizer

byte_tokenizer: byte_tokenizer.cpp
	$(CC) $(CFLAGS) -o byte_tokenizer byte_tokenizer.cpp

bpe_tokenizer: bpe_tokenizer.cpp
	$(CC) $(CFLAGS) -o bpe_tokenizer bpe_tokenizer.cpp

clean:
	rm -rf byte_tokenizer bpe_tokenizer *.dSYM
