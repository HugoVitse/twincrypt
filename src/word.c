#include "word.h"
#include "types.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

Word* createWord(WordSizes size)
{
    Word* ret = calloc(1, sizeof(Word));
    if(ret == NULL) {
        printf("[ERROR] Failed to allocate memory for a Word Struct");
        exit(0);
    }

    ret->size = size;
    ret->intSize = size == S32 ? 4 : 8;
    ret->word32 = NULL;
    ret->word64 = NULL;

    switch(size) {
        case S32:
            ret->word32 = calloc(1, sizeof(unsigned long));
            break;
        case S64:
            ret->word64 = calloc(1, sizeof(unsigned long long));
            break;
        default:
            printf("[ERROR] Invalide word size.\n");
            exit(0);

    }

    return ret;
}

void destroyWord(Word* word)
{
    switch(word->size) {
        case S32:
            free(word->word32);
            break;
        case S64:
            free(word->word64);
            break;
        default:
            printf("[ERROR] Invalide word size.\n");
            exit(0);

    }
    free(word);
}

void printWordHexa(Word* word)
{
    switch(word->size) {
        case S32:
            printf("%08lX", *word->word32);
            break;
        case S64:
            printf("%016llX", *word->word64);
            break;
        default:
            printf("[ERROR] Invalide word size.\n");
            exit(0);
    }
    printf("\n");
}

void setHexValue(Word* word, char* value)
{


    if(strlen(value) != 2*word->intSize) {
        printf("[ERROR] Size of hex value doesn't match word size\n");
        exit(0);
    }
    unsigned long long FinalintValue = 0;

    for(int i = 0; i < strlen(value); i+=2){
        unsigned long long intValue = 0;
        for(int j = 0; j <= 1; j+=1) {

            if(value[i+j] >= MIN_ASCII_DIGIT && value[i+j] <= MAX_ASCII_DIGIT) {
                intValue += ((int)(value[i+j]) - MIN_ASCII_DIGIT) * (j==0 ? 16 : 1);
            }
            if(value[i+j] >= MIN_ASCII_HEX_LETTER && value[i+j] <= MAX_ASCII_HEX_LETTER) {
                intValue += ((int)(value[i+j]) - MIN_ASCII_HEX_LETTER + 10) * (j==0 ? 16 : 1);
            }

        }
        FinalintValue |= (intValue << ((strlen(value) / 2)-1-(i/2))*8);
    }
    switch(word->size) {
        case S32:
            *word->word32 = (unsigned long) FinalintValue;
            break;
        case S64:
            *word->word64 = FinalintValue;
            break;
        default:
            printf("[ERROR] Invalide word size.\n");
            exit(0);
    }


}

void xor(Word* toXor, const Word* with)
{
    if(toXor->size != with->size) {
        printf("[ERROR] Can't XOR two words that have differents size\n");
        exit(0);
    }
    switch(toXor->size) {
        case S32:
            *toXor->word32 ^= *with->word32;
            break;
        case S64:
            *toXor->word64 ^= *with->word64;
            break;
        default:
            printf("[ERROR] Invalide word size.\n");
            exit(0);
    }

}

Word* Xor(Word* word1, Word* word2) {
    if(word1->size != word2->size) {
        printf("[ERROR] Can't XOR two words that have differents size\n");
        exit(0);
    }
    Word* ret = createWord(word1->size);
    switch(ret->size) {
        case S32:
            *ret->word32 = *word1->word32;
            *ret->word32 ^= *word2->word32;
            break;
        case S64:
            *ret->word64 = *word1->word64;
            *ret->word64 ^= *word2->word64;
            break;
        default:
            printf("[ERROR] Invalide word size.\n");
            exit(0);
    }

    return ret;

}
