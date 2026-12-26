# Byte-Pair-Encoding Tokenizer in C++

## About This Project
This is a project I wanted to do after learning about byte-pair-encoding tokenizers. I am currently also learning more about systems programming and concurrency/parallelism for the first time, so I decided to implement this in C++ as a challenge for myself.

I figured that this would be a relevant project for myself to improve my skills in understanding LLMs as well as implementing things from scratch by truly understanding what happens under the hood.

## Usage
```
make bpe_tokenizer
>>> ./bpe_tokenizer <train file> <test file> <num merges>
>>> ./bpe_tokenizer // for short default
```

```
>>> ./bpe_tokenizer

>>> Initializing tokenizer...
    77 79 66 89 45 68 73 4879 6169 9965 4878 32 7481 596 2330 66 273 72 262 1195 77 519 3435 101 304 69 88 84 82 6195 84 83 7278 1417 1909 622 867 746 1413 1904 351 95 71 2256 301 95 7278 3205 2887 101 257 314 112 706 512 1079 1444 1704 3476 362 2739 256 2687 987 266 1410 10 32 2802 415 2999 1904 351 95 10123 95 7278 2965 266 3742 462 2914 1321 746 1038 2457 3477 1845 32 1044 7088 2330 351 95 1044 2524 
    MOBY-DICK or, THE WHALE.
    By Herman Melville

    EXTRACTS.

    “And God created great whales.” —_Genesis_.

    “Leviathan maketh a path to shine after him; One would think the deep
    to be hoary.” —_Job_.

    “Now the Lord had prepared a great fish to swallow up Jonah.”
    —_Jonah_.
```


