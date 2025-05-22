#ifndef WORD_AND_SENCES_
#define  WORD_AND_SENCES_
#include "magicVector.h"

typedef struct WordAndSentences_
{
    StringPart* word;
    MagicVector* sentences; // StringPart* <=== data
}WordAndSentences;


WordAndSentences* makeWordAndSentences(StringPart* word,
        MagicVector* sentences);


void printWordAndSentences(WordAndSentences* ws);


void freeWordAndSentences(WordAndSentences** ws);

int cmpWordAndSentences(void* l, void *d);

#endif