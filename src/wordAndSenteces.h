#ifndef WORD_AND_SENCES_
#define  WORD_AND_SENCES_
#include "magicVector.h"

typedef struct WordAndSentences_
{
    char* fileName; // Samo za serach ga koristim
    StringPart* word;
    MagicVector* sentences; // StringPart* <=== data
    int occuranceNumber; // za brojanje koliko recenica za word
}WordAndSentences;


WordAndSentences* makeWordAndSentences(StringPart* word,
        MagicVector* sentences);

WordAndSentences* makeWordAndSentencesAndAlloc(char* word, int wordLen, char* fristSentence, int sentenceLen);


void printWordAndSentences(void* textBeforeString,void* wsp,void* textAterString);


void freeWordAndSentences(WordAndSentences** ws);
void freeWordAndSentencesAdapter(void **data);
int cmpWordAndSentences(void* l, void *d);

#endif