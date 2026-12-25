# Byte-Pair-Encoding Tokenizer in C++

## About This Project
This is a project I wanted to do after learning about byte-pair-encoding tokenizers. I am currently also learning more about systems programming and concurrency/parallelism for the first time, so I decided to implement this in C++ as a challenge for myself.

I figured that this would be a relevant project for myself to improve my skills in understanding LLMs as well as implementing things from scratch by truly understanding what happens under the hood.

## Usage
```
make bpe_tokenizer
./bpe_tokenizer <train file> <test file> <num merges>
./bpe_tokenizer // for short default
```
