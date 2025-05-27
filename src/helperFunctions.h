#ifndef HELPER_CEPLER
#define HELPER_CEPLER
#include "constants.h"
#include <malloc.h>
#include <string.h>
#include <math.h>
#include <sys/stat.h>
#include <unistd.h>   // za getcwd
#include <limits.h>   // za PATH_MAX, ako želiš veći buffer
#include <unistd.h>  // getcwd
#include <string.h>
#include <stdio.h>
#include <limits.h>

#include "magicVector.h"

char* copyStringAndAllocateIt(const char* s,unsigned long maxSz);

void makeAbsolutePathNoMatterIDE(const char* fname, char* buf, size_t bufsize);

int estimateNumberOfBuckets(const char* fileName) ;
long getFileSize(const char* fileName) ;

int isEndOfSentence(char c);
int isRealSentenceEnd(const char* fileContent,  unsigned long* i,unsigned long  fileLen) ;
int loadCensoredWords();
void printCensoredWords();
void freeCensoredWords();

int jedan(void*l,void*d);
int minusJedan(void*l,void*d);


#endif