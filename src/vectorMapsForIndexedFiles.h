


#ifndef VECTORMAPSFORINDEXEDFILES_H
#define VECTORMAPSFORINDEXEDFILES_H

#include "concurrentHashMap.h"

typedef struct tVectorMapForIndexedFiles {
    MagicVector* maps; // mapH*
    pthread_mutex_t lock;
}VectorMapForIndexedFiles;

VectorMapForIndexedFiles* makeVectorMapForIndexedFiles();

int insertNewMapAtTheEndOfVectorMapForIndexedFiles(VectorMapForIndexedFiles* vectorMap,MapH*map);

MagicVector* returnWordsAndSentencesPerMapInVectorOfMapsSortedDescendingByOccur(VectorMapForIndexedFiles* vectorMap,char* word);

void freeVectorMapForIndexedFiles(VectorMapForIndexedFiles** map);

#endif //VECTORMAPSFORINDEXEDFILES_H
