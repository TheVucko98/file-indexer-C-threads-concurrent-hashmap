#include "stringPart.h"


StringPart* makeString(char* stringStart, int len){
    StringPart* sp = (StringPart*) malloc(sizeof(StringPart));

    sp->stringStart = stringStart;
    sp->len = len;

    return sp;

}


void printStringPart(StringPart* sp){
    printf("%.*s\n", sp->len,sp->stringStart);
}