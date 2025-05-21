#include  <stdio.h>

#include "magicVector.h"
#include "testMagicVector.h"

void testLowerBoundStringParts(){
    MagicVector* m = makeMagicVector(cmpStringPart);


    char s[] = "auild ciles fave aave written to: /home/darko/Desktop/OS_RAF_MilosPowerUser/dz4.1/hw4-Devilbull/build";
    insertSorted(m,makeString(&s[0],5));
    insertSorted(m,makeString(&s[6],5));
    insertSorted(m,makeString(&s[12],4));
    insertSorted(m,makeString(&s[17],4));

    printf("Vector with size [%d] \n",m->cap);
    for (int i = 0; i < m->sz; i++)
    {
        printStringPart(m->data[i]);
        char *tmp = "b";
        StringPart* tmpPart =makeString(tmp,1);
        int j = lowerBound(m,tmpPart);
        if(j < m->sz){
            printf("   Finding string : ");
            printStringPart(tmpPart);
            printf("  ----> lowerBound found: ");
            printStringPart(m->data[j]);
        }
        free(tmpPart);
    }
         
    freeMagicVector(&m,free);
   
}