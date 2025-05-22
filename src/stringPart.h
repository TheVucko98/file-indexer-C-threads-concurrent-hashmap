#ifndef STRING_PART_H
#define STRING_PART_H

#include <malloc.h>
#include <stdio.h>
#include "helperFunctions.h"
#include <string.h>
typedef struct StringPart_
{
    char* stringStart;
    int len;
} StringPart;

StringPart* makeStringPart(char* stringStart, int len);

int cmpStringPart(void *x, void *y);

void printStringPart(void* textBefore,void* s, void* textAter);

void freeStringPart(void** s);
#endif