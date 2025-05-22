#include  <stdio.h>

#include "wordAndSenteces.h"
#include "magicVector.h"
#include "testMagicVector.h"
#include <stdlib.h>

void testMagicVectorLowerBoundStringParts(){
    MagicVector* m = makeMagicVector(cmpStringPart,printStringPart);

    if(m == NULL){
        exit(-1) ;
    }
    char s[] = "auild ciles fave aave written to: /home/darko/Desktop/OS_RAF_MilosPowerUser/dz4.1/hw4-Devilbull/build";
    insertSorted(m,makeStringPart(&s[0],5));
    insertSorted(m,makeStringPart(&s[6],5));
    insertSorted(m,makeStringPart(&s[12],4));
    insertSorted(m,makeStringPart(&s[17],4));

    printf("Vector with size [%d] \n",m->cap);
    for (int i = 0; i < m->sz; i++)
    {
        printStringPart(NULL,m->data[i],NULL);
        char *tmp = "b";
        StringPart* tmpPart =makeStringPart(tmp,1);
        int j = lowerBound(m,tmpPart);
        if(j < m->sz){
            printf("   Finding string : ");
            printStringPart(NULL,tmpPart,NULL);
            printf("  ----> lowerBound found: ");
            printStringPart(NULL,m->data[j],NULL);
        }
        free(tmpPart);
    }
    printMagicVector(NULL,m,"\n");
    WordAndSentences* ws = makeWordAndSentences(makeStringPart(&s[22],7),m);

    printWordAndSentences(ws);
    freeWordAndSentences(&ws);
    
   
}

void testMagicVector(){
    testMagicVectorLowerBoundStringParts();
}