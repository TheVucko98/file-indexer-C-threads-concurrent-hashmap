#include "magicVector.h"
#include <stdlib.h>


MagicVector* makeMagicVector(int (*cmp) (void*, void*)){
    MagicVector* mg = (MagicVector*) malloc(sizeof(MagicVector));
    if(!mg){
        return NULL;
    }
    mg->sz = 0;
    mg->cap = 2;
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
    mg->cmp = cmp;
    
    return mg;
}

void insertSorted(MagicVector* m, void* data){
    int i = lowerBound(m,data);
    void*old = m->data[i];
    void* new;
    for (int j = i; j < m->sz; j++)
    {   new = old;
        old = m->data[j+1];
        m->data[j+1] = new;
    }
    
    m->data[i] = data;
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

void freeMagicVector(MagicVector** mg, void (*freeData)(void *)){
    MagicVector* m = *mg;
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

void* getDataAtIndex(MagicVector* m,int ind){
    void* data = NULL;
    if(ind < 0 || ind >= m->sz){
      return data;  
    }
    data = m->data[ind];

    return data;
}


int lowerBound(MagicVector* m,void * x ){
    int l = 0, d = m->sz-1;
    int i;
    while(l <= d){
        i = (d-l)/2 + l;
        int cmpVal = cmpStringPart(m->data[i],x);
    
        if(cmpVal >= 0){
            d = i  - 1;
        }else{
            l = i + 1;
        }
    }

    return l;

}