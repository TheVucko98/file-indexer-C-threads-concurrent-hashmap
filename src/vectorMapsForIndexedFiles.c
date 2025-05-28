


#include "vectorMapsForIndexedFiles.h"


void printMapWrapper(void*bef, void*m, void*aft) {
    (void ) bef;
    (void) aft;
    if (m) {
        printMap(m);
    }
}

void freeMapWrapper(void**m) {
    if (m) {
        freeMap((MapH**)m);
    }
}

VectorMapForIndexedFiles * makeVectorMapForIndexedFiles() {
    VectorMapForIndexedFiles* vectorMapForIndexedFiles = malloc(sizeof(VectorMapForIndexedFiles));
    if (vectorMapForIndexedFiles == NULL) {
        return NULL;
    }
     vectorMapForIndexedFiles->maps = makeMagicVector(minusJedan,printMapWrapper);
    if (vectorMapForIndexedFiles->maps == NULL) {
        free(vectorMapForIndexedFiles);
        return NULL;
    }

    if (pthread_mutex_init(&vectorMapForIndexedFiles->lock, NULL) != 0) {
        freeMagicVector(&vectorMapForIndexedFiles->maps,freeMapWrapper);
        free(vectorMapForIndexedFiles);
        return NULL;
    }


    return vectorMapForIndexedFiles;
}
// Veoma kratko zakljucava mapu, O(logn) vremenski u odnosu na velicinu mape i dodaje na kraj
int insertNewMapAtTheEndOfVectorMapForIndexedFiles(VectorMapForIndexedFiles *vectorOfMaps,MapH*map) {
    if (!vectorOfMaps) {
        return -1;
    }
    pthread_mutex_lock(&vectorOfMaps->lock);
    insertSorted(vectorOfMaps->maps,map);
    pthread_mutex_unlock(&vectorOfMaps->lock);


    return 0;
}

int byOccur(void* l, void* d) {
    WordAndSentences * lws = l, * dws = d;
    int lnmbr = lws->occuranceNumber;
    int dmbr = dws->occuranceNumber;

    return dmbr - lnmbr;
}
// Lock samo da uzme koliko ima referenci na mape u njemu, bilo obradjene bilo poluobradjene, veoma kratko O(1)
// Da nema loka, mozda bi imalo problema sa poslednjom mapom, jer je npr writer tek dodaje u ovaj niz
// Onaj koji dobije ovaj vektor mora da ga free sa 2. argumentom  "freeWordsAndSentences"
MagicVector* returnWordsAndSentencesPerMapInVectorOfMapsSortedDescendingByOccur(VectorMapForIndexedFiles* vectorMap,char* word) {
    if (!vectorMap || !word || strlen(word) < 1) {
        return NULL;
    }
    MagicVector* wordsByOccur = makeMagicVector(byOccur,printWordAndSentences);
    if (!wordsByOccur) {
        return NULL;
    }
    int brMaps;
    pthread_mutex_lock(&vectorMap->lock);
    brMaps = vectorMap->maps->sz;
    pthread_mutex_unlock(&vectorMap->lock);
    for (int i = 0; i < brMaps; i++) {
        WordAndSentences* ws = findWordAndSentencesInMap(getDataAtIndex(vectorMap->maps,i),word);

        if (ws) {
            ws->fileName = ((MapH*)getDataAtIndex(vectorMap->maps,i))->fileName;
            insertSorted(wordsByOccur,ws);
        }
    }

    return wordsByOccur;
}

void freeVectorMapForIndexedFiles(VectorMapForIndexedFiles **vectorMap) {
    VectorMapForIndexedFiles* vectorMapForIndexedFiles = *vectorMap;
    freeMagicVector(&vectorMapForIndexedFiles->maps,freeMapWrapper);
    pthread_mutex_destroy(&vectorMapForIndexedFiles->lock);
    free(vectorMapForIndexedFiles);
    *vectorMap = NULL;
}
