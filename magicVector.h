#include "stringPart.h"

typedef struct magicVector_
{
    void** data;
    int sz;
    int cap;
    int (*cmp) (void*, void*);
}MagicVector;


MagicVector* makeMagicVector(int (*cmp) (void*, void*));

void insertSorted(MagicVector* m, void* data); // Amortizovano O(1)

void freeMagicVector(MagicVector** mg, void (*freeData)(void *));

void* getDataAtIndex(MagicVector* m, int ind);

int lowerBound(MagicVector* m,void * x );