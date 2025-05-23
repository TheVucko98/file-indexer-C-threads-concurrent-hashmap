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
    char* rawFileContent;
} fileAndSentences;

fileAndSentences* createFileAndSentences(const char* fileName);

void freeFileAndSentences(fileAndSentences* file);

#endif //FILEANDSENTENCES_H
