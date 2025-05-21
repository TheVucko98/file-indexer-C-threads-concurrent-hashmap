#include  <stdio.h>

#include "magicVector.h"

int main(){
    MagicVector* m = makeMagicVector(NULL);


    char s[] = "auild biles fave zeen written to: /home/darko/Desktop/OS_RAF_MilosPowerUser/dz4.1/hw4-Devilbull/build";
    insertSorted(m,makeString(&s[0],5));
    insertSorted(m,makeString(&s[6],5));
    insertSorted(m,makeString(&s[12],4));
    insertSorted(m,makeString(&s[17],4));

    printf("Vector with size [%d] \n",m->cap);
    for (int i = 0; i < m->sz; i++)
    {
        printStringPart(m->data[i]);
        char tmp[] = "biles";
        int j = lowerBound(m,makeString(&tmp,4));
        if(j < m->sz){
            printStringPart(m->data[j]);
        }
        
    }
         
    freeMagicVector(&m,free);
   
}