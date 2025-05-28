

#ifndef CONCURRENTHASHMAP_H
#define CONCURRENTHASHMAP_H
#include "bucket.h"
#include "fileAndSentences.h"
#include <pthread.h>
  typedef struct  mapHt{
      Bucket** entries;
      char* fileName;
      int bucketSize;
      fileAndSentences* fs;
  }MapH;
int  inCensoredWords(MagicVector* censoredWords,StringPart * wP);


MapH* allocMap(const char* fileName__);

int indexFileAndWriteInfoIntoMapUsingNumberOfThreads(MapH* mapH, unsigned long n);

void insertIntoMap(const MapH* map,char* word, int wordLen, char* firstSentence, int sentenceLen);

WordAndSentences* findWordAndSentencesInMap(const MapH* map, char* word);

void printMap(MapH* map);

void freeMap(MapH** map_);
#endif //CONCURRENTHASHMAP_H
