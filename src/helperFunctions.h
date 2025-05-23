#ifndef HELPER_CEPLER
#define HELPER_CEPLER
#include "constants.h"
#include <malloc.h>
#include <string.h>
#include <math.h>
#include <sys/stat.h>

char* copyStringAndAllocateIt(const char* s,int maxSz);

void makePathForFileForCurrentProject(const char* fname, char* buf, size_t bufsize);

int estimateNumberOfBuckets(const char* fileName) ;
long getFileSize(const char* fileName) ;



#endif