#include "magicVector.h"


magicVector* makeMagicVector(){
    magicVector* mg = (magicVector*) malloc(sizeof(magicVector));
    if(!mg){
        return NULL;
    }
    mg->sz = 0;
    mg->cap = 10;
    void** data = (void**) malloc(mg->cap*sizeof(void*));
    if(!data){
        free(mg);
        return NULL;
    }
    for (int i = 0; i < mg->cap; i++)
    {
        data[i] = NULL;
    }
    mg->data = data;
    
    return mg;
}

void pushBack(magicVector* m, void* data){
    m->data[m->sz] = data;
    m->sz++;
    if(m->sz  == m->cap){
        m->data = (void**) realloc(m->data,2*m->cap*sizeof(void*));
        if(!m->data){
            printf("pushBack-> \n realloc \n ||| failure of epic proportions!");
            exit(-1);
        }
        m->cap = m->cap*2;
    }
}

void freeMagicVector(magicVector** mg, void (*freeData)(void *)){
    magicVector* m = *mg;
    for(int i = 0; i < m->sz; i++)
    {   
        if(freeData){
            freeData(m->data[i]);
        }
        m->data[i] = NULL;
    }
    free(m->data);
    free(m);
    *mg = NULL;
    
}

void* getDataAtIndex(magicVector* m,int ind){
    void* data = NULL;
    if(ind < 0 || ind >= m->sz){
      return data;  
    }
    data = m->data[ind];

    return data;
}