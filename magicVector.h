#include "stringPart.h"

typedef struct magicVector_
{
    void** data;
    int sz;
    int cap;
}magicVector;


magicVector* makeMagicVector();

void pushBack(magicVector* m, void* data);

void freeMagicVector(magicVector** mg, void (*freeData)(void *));

void* getDataAtIndex(magicVector* m, int ind);