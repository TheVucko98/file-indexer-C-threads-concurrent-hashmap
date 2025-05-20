#include <malloc.h>
#include <stdio.h>
typedef struct StringPart_
{
    char* stringStart;
    int len;
}  StringPart;

StringPart* makeString(char* stringStart, int len);



void printStringPart(StringPart* sp);