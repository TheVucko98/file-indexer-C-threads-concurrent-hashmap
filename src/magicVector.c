#include "magicVector.h"
#include <stdlib.h>

// Ako mu dam:
// cmp  ------->  po njemu radi insert
// ako dam cmp koji uvek vraca :
//   -1     -----  uvek na kraj stavlja novi_ELEMENT
//    1     -------  uvek na pocetak stavlja novi_ELEMENT
MagicVector* makeMagicVector(int (*cmp) (void*, void*),void (*print) (void*,void*,void*)){
    if(cmp == NULL ){
        printf(" makeMagicVector Nisi dao komparator!\n");
        return NULL;
    }
    if(print == NULL ){
        printf("makeMagicVector Nisi dao printF!\n");
        return NULL;
    }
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
    mg->print = print;
    return mg;
}

void insertSorted(MagicVector* m, void* data){
    if(!m || !data){
        return;
    }
     if(m->sz  == m->cap){
        void ** p = (void**) realloc(m->data,2*m->cap*sizeof(void*));
        
        if(!p){
                printf("InsertSorted in Vector, no more memory on HEAP!\n");
            return ;
        }
        m->data =  p;
        m->cap = m->cap*2;
    }
    int i = lowerBound(m,data);
    
    for (int j = m->sz; j >i; j--)
    { 
        m->data[j] = m->data[j-1];
    }
    
    m->data[i] = data;
    m->sz++;
   
}

void freeMagicVector(MagicVector** mg, void (*freeData)(void **)){
    if(!mg || !*mg ){
        return;
    }
    MagicVector* m = *mg;
    for(int i = 0; i < m->sz; i++)
    {   
        if(freeData){
            freeData(&m->data[i]);
        }
    }
    free(m->data);
    free(m);
    *mg = NULL;
    
}

void* getDataAtIndex(MagicVector* m,int ind){
    
    void* data = NULL;
    if(!m || ind < 0 || ind >= m->sz){
      return data;  
    }
    data = m->data[ind];

    return data;
}

// Ako vrati l == sz, nema ga u vektoru zasigurno
int lowerBound(MagicVector* m,void * x ){
    if(!m || !x){
        return -1   ;
    }
    int l = 0, d = m->sz-1;
    int i;
    while(l <= d){
        i = (d-l)/2 + l;
        int cmpVal = m->cmp(m->data[i],x);
    
        if(cmpVal >= 0){
            d = i  - 1;
        }else{
            l = i + 1;
        }
    }

    return l;

}

void printMagicVector(void* textBeforeString,MagicVector* m,void* textAterString){
     if(!m){
        return;
     }
    if (textBeforeString) {
        printf("%s ",(char*) textBeforeString);
    }
    for (int i = 0; i < m->sz; i++)
    {
        m->print("--->\n",m->data[i],NULL);
    }
    if (textAterString) {
        printf("%s ",(char *) textAterString);
    }
    
}
