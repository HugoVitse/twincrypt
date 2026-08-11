#pragma once
#include "types.h"

#define MIN_ASCII_DIGIT 48
#define MAX_ASCII_DIGIT 57

#define MIN_ASCII_HEX_LETTER 65
#define MAX_ASCII_HEX_LETTER 70

typedef struct Word {
    union {
        unsigned long* word32;
        unsigned long long* word64;
    };
    WordSizes size;
    int intSize;
} Word;

Word* createWord(WordSizes size);
void destroyWord(Word* word);
void printWordHexa(Word* word);

void setHexValue(Word* word, char* value);
void xor(Word* toXor, const Word* with);
Word* Xor(Word* word1, Word* word2);
