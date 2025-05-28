#include "stringPart.h"


StringPart* makeStringPart(char* stringStart, unsigned long len){
    StringPart* sp = (StringPart*) malloc(sizeof(StringPart));

    sp->stringStart = stringStart;
    sp->len = len;

    return sp;

}
// Ako das null stavlja newLine na kraj i nista na pocetak
void printStringPart(void* textBefore, void* s, void* textAter) {
    StringPart* sp = (StringPart*)s;
    
    if (textBefore) {
        printf("%s", (char*)textBefore);
    }

    fwrite(sp->stringStart, 1, sp->len, stdout);

    if (textAter) {
        printf("%s", (char*)textAter);
    } else {
        printf("\n");
    }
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


void freeStringPart(void** s){
    StringPart* sp = *(StringPart**)s;
    free(sp);
    *s = NULL;
}