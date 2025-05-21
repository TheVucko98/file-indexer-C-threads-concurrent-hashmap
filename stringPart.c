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

int cmpStringPart(void *x, void *y){

    StringPart* l = (StringPart*)x;
    StringPart* d = (StringPart*)y;
   
    int len = l->len <= d->len ? l->len : d->len;
    if(len == 0){

        if(l->len == 0 && d->len == 0) return 0;
     
        return (l->len < d->len) ? -1 : 1;
    }

    for (int i = 0; i < len; i++){
        int diff =  l->stringStart[i] - (unsigned char)d->stringStart[i];
        if(diff != 0) return diff;
    }

   
    if(l->len == d->len) return 0;
    return (l->len < d->len) ? -1 : 1;
}
