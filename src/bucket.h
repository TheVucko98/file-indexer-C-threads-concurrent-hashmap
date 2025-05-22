#ifndef BUCKET_ALL_THET
#define BUCKET_ALL_THET

#include "wordAndSenteces.h"
#include <pthread.h>

typedef struct bucket_
{
    MagicVector* words; // WordAndSentences*  <---- data
    pthread_mutex_t lock;
}Bucket;

Bucket* makeBucket();

void insertIntoBucket(Bucket* b,char* word, int wordLen, char* fristSentence, int sentenceLen);
void freeBucket(Bucket** bucket);

#endif