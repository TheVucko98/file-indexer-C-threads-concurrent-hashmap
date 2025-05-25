#ifndef MAGIC_MIKE
#define  MAGIC_MIKE
#include "stringPart.h"

typedef struct magicVector_
{
    void** data;
    int sz;
    int cap;
    int (*cmp) (void*, void*);
    void (*print) (void*,void*,void*);
}MagicVector;

extern MagicVector* censoredWords;

MagicVector* makeMagicVector(int (*cmp) (void*, void*),void (*print) (void*,void*,void*));

void insertSorted(MagicVector* m, void* data); // Amortizovano O(1)

void freeMagicVector(MagicVector** mg, void (*freeData)(void **));

void* getDataAtIndex(MagicVector* m, int ind);

int lowerBound(MagicVector* m,void * x );

void printMagicVector(void* textBeforeString,MagicVector* m,void* textAterString);


#endif