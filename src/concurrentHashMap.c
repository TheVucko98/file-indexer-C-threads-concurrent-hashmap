#include "concurrentHashMap.h"

#include <malloc.h>


// Dan Bernstein, made
unsigned int getHash(const char *s,int wordLength) {
    unsigned int h = 5381;
    unsigned int c;

    while (wordLength-- && (c = *s++))
        h = ((h << 5) + h) + c; // h * 33 + c

    return h;
}




// prima relative path u odnosu na "data folder"
MapH* allocMap(const char* fileName__){
    if(!fileName__){
        return NULL;
    }
    char fileName_[256];
   //
    makeAbsolutePathNoMatterIDE(fileName__,fileName_,sizeof(fileName_));
    int bucketSize = estimateNumberOfBuckets(fileName_);
    if (bucketSize == -1) {
        return NULL;
    }
    char* fileName = copyStringAndAllocateIt(fileName_,MAX_WORD_LEN);
    if(!fileName){
        return  NULL;
    }
            //
    Bucket** entries = (Bucket**) malloc(bucketSize * sizeof(Bucket*));
    if (!entries) {
        free(fileName);
        return NULL;
    }
    for (int i = 0; i < bucketSize; ++i) {
        entries[i] = makeBucket();
    }
    //
    MapH *map= (MapH*) malloc(sizeof(MapH));
    if(!map){
        free(entries);
        free(fileName);
        return NULL;
    }
    map->entries = entries;
    map->fileName = fileName;
    map->bucketSize = bucketSize;
    return map;
}

void insertIntoMap(const MapH* map,char* word, int wordLen, char* firstSentence, int sentenceLen)
{
    unsigned int hashID = getHash(word,wordLen) % map->bucketSize;
    Bucket* bucket = map->entries[hashID];
    insertIntoBucket(bucket, word, wordLen, firstSentence, sentenceLen);
}



void printMap(MapH* map) {
    if (!map || !map->entries) return;
    printf("\n Map CONTENT for file -> | %s | \n\n", map->fileName);
    for (int i = 0; i < map->bucketSize; ++i) {

        Bucket* bucket = map->entries[i];
        if (!isEmptyBucket(bucket)) {
            printf("--------Bucket %d. : --------------\n\n", i);
            printBucket(bucket);
            printf("\n");
        }




    }
}


void freeMap(MapH** map_){
    MapH* map = *map_;
    if(!map){
        return;
    }
    free(map->fileName);
    map->fileName = NULL;
    for (int i = 0; i < map->bucketSize; ++i) {
        if (map->entries[i] != NULL) {
            freeBucket(&map->entries[i]);
        }
    }
    free(map->entries);
    map->entries = NULL;
    free(map);
    *map_ = NULL;
}