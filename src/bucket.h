#ifndef BUCKET_ALL_THET
#define BUCKET_ALL_THET

#include "wordAndSenteces.h"
#include <pthread.h>

typedef struct bucket_
{
    MagicVector* words; // WordAndSentences*  <---- data
    pthread_mutex_t lock;
}Bucket;
int isEmptyBucket(Bucket* bucket);
// Pravi prazan bucket
Bucket* makeBucket();
// Zaljucava bucket
void insertIntoBucket(Bucket* b,char* word, int wordLen, char* fristSentence, int sentenceLen);
// Ne zakljucava,
// ali pretpostavljam da samo hesh mapu ko brise zove ovo i to je 1 osoba
// tj da je uradjeno ciscenje tek kada svi threadovi budu zavrsili
void freeBucket(Bucket** bucket);
// Zakljucava bucket
void printBucket(Bucket* bucket);
// Poziva find koji zakljucava  i pravi duboku kopiju
void printBucketForWord(Bucket* b, char* word, int wordLen);
// zakljucava  i pravi duboku kopiju WordAndSentence, mora onaj ko koristi da oslobdi
WordAndSentences* findSentencesForWordInBucket(Bucket* b,char* fileWord, int wordLen);
#endif