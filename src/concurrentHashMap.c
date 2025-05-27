#include "concurrentHashMap.h"

#include <ctype.h>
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
    map->fileName = copyStringAndAllocateIt(fileName__,MAX_WORD_LEN);
    map->bucketSize = bucketSize;
    map->fs = NULL;
    return map;
}


typedef struct ThreadContent_ {
    MapH *map;
    unsigned long firstIndexInArrayOfSentences;
    unsigned long nmbrOfSentences;
}ThreadContent;


int  inCensoredWords(MagicVector* censoredWords,StringPart * wP) {

    int i = lowerBound(censoredWords,wP);
    if (censoredWords != NULL && i < censoredWords->sz) {
        if (cmpStringPart(wP, getDataAtIndex(censoredWords,i)) == 0) {
            return -1;
        }
    }


    return 0;
}
void* threadFunction(void *p) {
    ThreadContent* content = (ThreadContent*) p;
    MapH *m = content->map;
    unsigned long firstIndexInArrayOfSentence = content->firstIndexInArrayOfSentences;
    unsigned long nmbrOfSentences = content->nmbrOfSentences;
    fileAndSentences* fs = m->fs;
    StringPart* sp = NULL;
    if (censoredWords== NULL || censoredWords->sz == 0) {
        char* wordStart = NULL;
        int wlen = 0;
        for (int i = 0; i < nmbrOfSentences; ++i) {

            sp=(StringPart*)getDataAtIndex(fs->arrayOfSentences,firstIndexInArrayOfSentence+i);
            int len = sp->len;
            int ind = 0;
            int end = ind;
            wordStart = sp->stringStart;
            while (end < len) {
                if (!isalnum(sp->stringStart[end]) && sp->stringStart[end] != '\'') {
                    if (sp->stringStart[end] == '\'') {
                        printf("Adsadkadas\n");
                        char* s = sp->stringStart+end;
                        char* l = wordStart;
                        int len = end - ind;
                    }
                    wordStart = sp->stringStart+ind;
                    wlen = end-ind;
                    while (wlen > 0 && !isalnum(wordStart[wlen-1])) {
                        wlen--;
                    }
                    if (wlen != 0) {

                        insertIntoMap(m,wordStart , wlen,sp->stringStart,sp->len);
                    }

                    ind = end;
                    while (ind < len && !isalnum(sp->stringStart[ind])) {
                        ind++;
                    }
                    end = ind;
                }else {
                    end++;
                }
            }
            wordStart = sp->stringStart+ind;
            wlen = end-ind;
            // Skidanje , i slicnih cuda sa kraja, zelim bez "rec, ili rec: itd" samo "rec"

            while (wlen > 0 && !isalnum(wordStart[wlen-1]) && sp->stringStart[wlen-1] != '\'') {
                wlen--;
            }
            if (wlen == 0) {
                continue;
            }
            insertIntoMap(m,wordStart , wlen,sp->stringStart,sp->len);

        }
    }else {
        MagicVector* wordsToBeAdded ;

        char* wordStart = NULL;
        int wlen = 0;

        for (int i = 0; i < nmbrOfSentences; ++i) {

            int censWas = 0;
            sp=(StringPart*)getDataAtIndex(fs->arrayOfSentences,firstIndexInArrayOfSentence+i);
            int ind = 0;
            int len = sp->len;
            int end = ind;
            wordStart = sp->stringStart;
            wordsToBeAdded = makeMagicVector(cmpStringPart,printStringPart);
            if (wordsToBeAdded == NULL) {
                return NULL;
            }
            while (end < len) {
                if (!isalnum(sp->stringStart[end]) && sp->stringStart[end] != '\'') {
                    wordStart = sp->stringStart+ind;
                    wlen = end-ind;
                    while (wlen > 0 && !isalnum(wordStart[wlen-1])) {
                        wlen--;
                    }
                    if (wlen != 0) {
                        StringPart* wP  =makeStringPart(wordStart,wlen);
                        if (inCensoredWords(censoredWords,wP)) {
                            freeMagicVector(&wordsToBeAdded,freeStringPart);
                            void* vwp = (void *)wP;
                            freeStringPart(&vwp);
                            censWas = 1;
                            break;
                        }
                        insertSorted(wordsToBeAdded,wP);
                    }

                    ind = end;
                    while (ind < len && !isalnum(sp->stringStart[ind])) {
                        ind++;
                    }
                    end = ind;
                }else {
                    end++;
                }
            }
            if (censWas) {
                continue;
            }
            wordStart = sp->stringStart+ind;
            wlen = end-ind;
            // Skidanje , i slicnih cuda sa kraja, zelim bez "rec, ili rec: itd" samo "rec"

            while (wlen > 0 && !isalnum(wordStart[wlen-1]) && sp->stringStart[wlen-1] != '\'') {
                wlen--;
            }

            if (wlen != 0) {
                StringPart* wP  =makeStringPart(wordStart,wlen);
                if (inCensoredWords(censoredWords,wP)) {
                    freeMagicVector(&wordsToBeAdded,freeStringPart);
                    void* vwp = (void *)wP;
                    freeStringPart(&vwp);
                    continue;
                }else {
                    insertSorted(wordsToBeAdded,wP);
                }
            }



            for (int k = 0; k < wordsToBeAdded->sz; ++k) {
                StringPart* strP = getDataAtIndex(wordsToBeAdded,k);
                insertIntoMap(m, strP->stringStart, strP->len,sp->stringStart,sp->len);

            }
            freeMagicVector(&wordsToBeAdded,freeStringPart);
        }

    }

    return NULL;
}

// Max 10 threadova



int indexFileAndWriteInfoIntoMapUsingNumberOfThreads(MapH* mapH, int n) {
    if (!mapH || mapH->fs != NULL || n <= 0) {
        return -1;
    }
    n = n > 10 ? 10 : n;

    fileAndSentences* fs = createFileAndSentences(mapH->fileName);
    if (!fs) {
        return -1;
    }
    mapH->fs = fs;

    unsigned long nmbrSentences = numberOfSentencesInFSstructure(mapH->fs);
    unsigned long off = nmbrSentences / n;
    unsigned long mod = nmbrSentences % n;

    pthread_t threads[10]; // maksimalno 10
    ThreadContent* contents = malloc(sizeof(ThreadContent) * n);

    if (!contents) {
        return -1; // alokacija nije uspela
    }

    unsigned long ind = 0;
    for (int i = 0; i < n; ++i) {
        contents[i].map = mapH;
        contents[i].firstIndexInArrayOfSentences = ind;
        contents[i].nmbrOfSentences = off + (i < mod ? 1 : 0);
       int ret = pthread_create(&threads[i], NULL, threadFunction, (void*)&contents[i]);
        if (ret != 0) {
            // Greška pri kreiranju threada - stopiraj dalje kreiranje
            // Sačekaj threadove koje si do sada uspešno kreirao
            for (int j = 0; j < i; ++j) {
                pthread_join(threads[j], NULL);
            }
            free(contents);
            return -1;
        }
        ind += contents[i].nmbrOfSentences;
    }

    for (int i = 0; i < n; ++i) {
       int ret = pthread_join(threads[i], NULL);
        if (ret != 0) {

        }
    }

    free(contents);
    return 0;
}


void insertIntoMap(const MapH* map,char* word, int wordLen, char* firstSentence, int sentenceLen)
{
    unsigned int hashID = getHash(word,wordLen) % map->bucketSize;
    Bucket* bucket = map->entries[hashID];
    insertIntoBucket(bucket, word, wordLen, firstSentence, sentenceLen);
}
// Ko dobije ovo on cisti ws, sve do pokazivaca na char* oni ne moraju
WordAndSentences* findWordAndSentencesInMap(const MapH* map, char* word) {
    int wordLen = strlen(word);
    unsigned int hashID = getHash(word,wordLen) % map->bucketSize;
    Bucket* bucket = map->entries[hashID];
    WordAndSentences* ws = findSentencesForWordInBucket(bucket, word, wordLen);
    if(!ws){
        return NULL;
    }
    return ws;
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
    if (map->fs) {
        freeFileAndSentences(&map->fs);
    }
    free(map->entries);
    map->entries = NULL;
    free(map);
    *map_ = NULL;
}