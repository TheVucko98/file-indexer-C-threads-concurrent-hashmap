//
// Created by aleksandar on 23.5.25..
//

#ifndef FILEANDSENTENCES_H
#define FILEANDSENTENCES_H
#include "helperFunctions.h"
#include "magicVector.h"


typedef struct fileAndSentences_ {
    char* fileName;
    MagicVector* arrayOfSentences;// char* tj recenice fajla sa '\0' i to alocirane
} fileAndSentences;

fileAndSentences* createFileAndSentences(const char* fileName);
int  readFileinBuffer(char** buffer, const char* realRelativePathFoFile);
void freeFileAndSentences(fileAndSentences** file);
unsigned long numberOfSentencesInFSstructure(fileAndSentences* fs);
#endif //FILEANDSENTENCES_H
