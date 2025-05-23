//
// Created by aleksandar on 23.5.25..
//

#include "fileAndSentences.h"

int  readFileinBuffer(char** buffer, const char* fileName) {




    return 0;
}

MagicVector*  makeArrayOfSentencesFromRawFileCOntentShallowCopy(const char *fileContent) {
    MagicVector* mv = (MagicVector*) malloc(sizeof(MagicVector));
    if (mv == NULL) {
        return NULL;
    }


    return mv;
}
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
    makePathForFileForCurrentProject(fileName,realRelativePathFoFile,sizeof(realRelativePathFoFile)/sizeof(char));
    char * fileContent ;
    if (readFileinBuffer(&fileContent, realRelativePathFoFile)!= 0) {

        free(fs->fileName);
        free(fs);
        return NULL;
    }
    fs->rawFileContent = fileContent;

    fs->arrayOfSentences = makeArrayOfSentencesFromRawFileCOntentShallowCopy(fileContent);
    if (!fs->arrayOfSentences) {

        free(fs->fileName);
        free(fs->rawFileContent);
        free(fs);
    }
    return fs;
}




void freeFileAndSentences(fileAndSentences **file) {
    fileAndSentences* fs = *file;
    free(fs->fileName);
    freeMagicVector(&fs->arrayOfSentences,free);
    free(fs->rawFileContent);
    free(fs);
    *file = NULL;

}
