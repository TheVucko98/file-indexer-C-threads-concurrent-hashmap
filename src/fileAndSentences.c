    #include "fileAndSentences.h"

#include <ctype.h>

#include "concurrentHashMap.h"

    int  readFileinBuffer(char** buffer, const char* realRelativePathFoFile) {
        long sz = getFileSize(realRelativePathFoFile);
        if (sz == -1) {
            return -1;
        }
        printf("A");
        char* fileBuffer = (char*) malloc((1+sz)*sizeof(char));
        if (fileBuffer == NULL) {
            return -1;
        }
        //
        FILE* f = fopen(realRelativePathFoFile, "rb");
        printf("fd = %d\n",f->_fileno);
        if (!f) {
            free(fileBuffer);
            return -1;
        }

        size_t bytesRead = fread(fileBuffer, 1, sz, f);
        fclose(f);

        if (bytesRead != (size_t)sz) {
            free(fileBuffer);
            return -1;
        }

        fileBuffer[sz] = '\0';  // za svaki slucaj

        *buffer = fileBuffer;
        return 0;
    }
    // Vraca recenicu ALOCIRANU po recenicu dok ne dodje do poslenje recenice u baferu ili kraja samog bafera
    // Ako je kraj ili greska ----> NULL vraca
    char * getNextSentence(const char* fileContent,unsigned long * i, unsigned long  fileLen) {
        // Prekosci sva prazna polja pre recenice
        while ((*i) < fileLen && isspace(fileContent[*i])) {
                *i += 1;
        }
        char* pStart =(char*) fileContent+*i;
        unsigned long sentLen = 0;
        int sentEnded = 0;
        while (*i < fileLen) {
            sentLen++;
            char c = fileContent[*i];
            if (isEndOfSentence(c)) {
                sentEnded = 1;
                *i = *i + 1; // Da bi nakon .!? stavio za sledecu recenicu start
                break;
            }
            *i = *i + 1;
        }
        if (sentEnded) {
            // alloc it and return it
            char* sentence = copyStringAndAllocateIt(pStart,sentLen);
            if (sentence != NULL) {
                return sentence;
            }
        }

        return NULL;

    }
    // Svaka recenica je alocirana i ima kraj kao '\0'
    void takeFileContentAndVectorAndAddSentences(const char* fileContent,  MagicVector* mv) {
        if (fileContent == NULL || mv == NULL) {
            return;
        }
        unsigned long i = 0;
        unsigned long fileLen = strlen(fileContent);
        char * sentence = getNextSentence(fileContent,&i,fileLen);
        while (sentence != NULL) {
            insertSorted(mv,sentence);
            sentence = getNextSentence(fileContent,&i,fileLen);
        }
    }

    void printString(void *bef, void *str, void *after) {
        printf("Sentence :   %s\n", (char *) str);
    }



    MagicVector*  makeArrayOfSentencesFromRawFileCOntentAndAllocateEachSentence(const char *fileContent) {
        MagicVector* mv = makeMagicVector(minusJedan,printString);
        if (mv == NULL) {
            return NULL;
        }

        takeFileContentAndVectorAndAddSentences(fileContent,mv);

        return mv;
    }
    // Prima :
//          ime fajla koji je u !!!!!!!! data folderu u projektu!!!!!
   // User must free it
    fileAndSentences * createFileAndSentences(const char *fileName) {
        if (fileName == NULL) {
            return NULL;
        }
        fileAndSentences *fs = malloc(sizeof(fileAndSentences));
        if (fs == NULL) {
            return NULL;
        }
        fs->fileName=copyStringAndAllocateIt(fileName, strlen(fileName));

        char realRelativePathFoFile[256];
        //
        makeAbsolutePathNoMatterIDE(fileName,realRelativePathFoFile,sizeof(realRelativePathFoFile)/sizeof(char));
        char * fileContent ;
        if (readFileinBuffer(&fileContent, realRelativePathFoFile)!= 0) {

            free(fs->fileName);
            free(fs);
            return NULL;
        }


        fs->arrayOfSentences = makeArrayOfSentencesFromRawFileCOntentAndAllocateEachSentence(fileContent);
        if (!fs->arrayOfSentences) {

            free(fs->fileName);

            free(fs);
            return NULL;
        }
        free(fileContent);
        return fs;
    }


    void freeM(void** b){
        free(*b);
        *b = NULL;
    }
// -1 ako je null sta je dato
unsigned long numberOfSentencesInFSstructure(fileAndSentences* fs) {
        if (fs) {
            return fs->arrayOfSentences->sz;
        }
        return -1;
    }
    void freeFileAndSentences(fileAndSentences **file) {
        fileAndSentences* fs = *file;
        free(fs->fileName);
        freeMagicVector(&fs->arrayOfSentences,freeM);

        free(fs);
        *file = NULL;

    }
