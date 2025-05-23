

#ifndef CONCURRENTHASHMAP_H
#define CONCURRENTHASHMAP_H
#include "bucket.h"

  typedef struct  mapHt{
      Bucket** entries;
      char* fileName;
      int bucketSize;
  }MapH;



MapH* allocMap(const char* fileName__);

void insertIntoMap(const MapH* map,char* word, int wordLen, char* firstSentence, int sentenceLen);

void printMap(MapH* map);

void freeMap(MapH** map_);
#endif //CONCURRENTHASHMAP_H
