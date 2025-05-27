    #include "fileAndSentences.h"

#include <ctype.h>

#include "concurrentHashMap.h"

    // Sent only variable that is not allocated, it will alocate
    int  readFileinBuffer(char** buffer, const char* absPath) {
        long sz = getFileSize(absPath);
        if (sz == -1) {
            return -1;
        }

        char* fileBuffer = (char*) malloc((1+sz)*sizeof(char));
        if (fileBuffer == NULL) {
            return -1;
        }
        //
        FILE* f = fopen(absPath, "rb");
        if (!f) {
            free(fileBuffer);
            return -1;
        }
        //printf("fd = %d\n",f->_fileno);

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




    // Vraca pokazivac na pocetak sledece recenice u fileContent buffer-u
    // Ako je kraj ili greska ----> NULL vraca
    char * getNextSentence(const char* fileContent,unsigned long * i, unsigned long  fileLen, unsigned long * sentenceLen) {
        // Prekosci sva prazna polja pre recenice
        while ((*i) < fileLen && isspace(fileContent[*i])) {
                *i += 1;
        }
        unsigned long startIndex = *i;
        //
        char* pStart =(char*) fileContent+*i;
        unsigned long sentLen = 0;
        int sentEnded = 0;
        while (*i < fileLen) {
            sentLen++;
             unsigned long oldI = *i;
            if (isRealSentenceEnd(fileContent,i,fileLen)) {
                sentEnded = 1;
                unsigned long newI = *i;
                sentLen +=  newI-oldI;
                *i = *i + 1; // Da bi nakon .!? stavio za sledecu recenicu start
                break;
            }
            *i = *i + 1;
        }
        if (sentEnded) {
            // alloc it and return it
            char* sentence = pStart;

            *sentenceLen = *i - startIndex;
            if (sentence != NULL) {
                return sentence;
            }
        }

        return NULL;

    }
    // Svaka recenica je pokazivac na fileContentWherePointerPointTo i zapamcena je kao StringPart
    void takeFileContentAndVectorAndAddSentences(const char* fileContent,  MagicVector* mv) {
        if (fileContent == NULL || mv == NULL) {
            return;
        }
        unsigned long i = 0;

        unsigned long fileLen = strlen(fileContent);
        unsigned long sentLen;
        char * sentStart = getNextSentence(fileContent,&i,fileLen,&sentLen);
        while (sentStart != NULL) {


            StringPart* sp = makeStringPart(sentStart, sentLen);
            if (sp) {
                insertSorted(mv,sp);
            }


            sentStart = getNextSentence(fileContent,&i,fileLen,&sentLen);
        }
    }





    MagicVector*  makeArrayOfSentencesFromRawFileCOntentAndAllocateEachSentence(const char *fileContent) {
        MagicVector* mv = makeMagicVector(minusJedan,printStringPart);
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

        fs->fileContentWherePointerPointTo = fileContent;

        fs->arrayOfSentences = makeArrayOfSentencesFromRawFileCOntentAndAllocateEachSentence(fileContent);
        if (!fs->arrayOfSentences) {
            free(fs->fileName);
            free(fs->fileContentWherePointerPointTo);
            free(fs);
            return NULL;
        }
        return fs;
    }



// -1 ako je null sta je dato
unsigned long numberOfSentencesInFSstructure(const fileAndSentences* fs) {
        if (fs) {
            return fs->arrayOfSentences->sz;
        }
        return -1;
    }
    void freeFileAndSentences(fileAndSentences **file) {
        fileAndSentences* fs = *file;
        free(fs->fileName);
        freeMagicVector(&fs->arrayOfSentences,freeStringPart);
        free(fs->fileContentWherePointerPointTo);
        free(fs);
        *file = NULL;

    }
