#include <malloc.h>
#include <stdio.h>
#include "helperFunctions.h"
#include <string.h>
typedef struct StringPart_
{
    char* stringStart;
    int len;
}  StringPart;

StringPart* makeString(char* stringStart, int len);

int cmpStringPart(void *x, void *y);

void printStringPart(StringPart* sp);