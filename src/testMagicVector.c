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

    printWordAndSentences(NULL,ws,NULL);
    freeWordAndSentences(&ws);
    
   
}

void test2(){
    printf("\n-------------test2-----------\n");
    char testWord[] = "test";
    char sentence1[] = "This is sentence one.";
    char sentence2[] = "Another sentence here.";
    char sentence3[] = "Last test sentence.";

    // Napravi StringPart za rec
    StringPart* wordPart = makeStringPart(testWord, strlen(testWord));

    // Napravi MagicVector za reci (sentences), koristi cmp i print za StringPart
    MagicVector* sentences = makeMagicVector(cmpStringPart, printStringPart);

    // Dodaj reci u sentences (ovde direktno napravimo StringPart za svaku rec)
    insertSorted(sentences, makeStringPart(sentence1, strlen(sentence1)));
    insertSorted(sentences, makeStringPart(sentence2, strlen(sentence2)));
    insertSorted(sentences, makeStringPart(sentence3, strlen(sentence3)));

    // Napravi WordAndSentences objekat
    WordAndSentences* ws = makeWordAndSentences(wordPart, sentences);

    // Ispisi WordAndSentences
    printWordAndSentences(NULL,ws,NULL);

    // Oslobodi memoriju
    freeWordAndSentences(&ws);

    if (ws == NULL) {
        printf("WordAndSentences i svi podaci uspešno oslobođeni.\n");
    } else {
        printf("Greska u oslobadjanju memorije.\n");
    }
}

void test3(){
        printf("\n-------------test3-----------\n");

      MagicVector* wordsVec = makeMagicVector(cmpWordAndSentences, printWordAndSentences);

    if (!wordsVec) {
        printf("Ne mogu da napravim MagicVector\n");
        return ;
    }

    // Pravimo nekoliko StringPart-ova za reči
    char *w1 = "test";
    char *w2 = "hello";
    char *w3 = "apple";

    // Kreiramo reci kao StringPart, ne pravimo kopije stringova, samo pokazivace na postojece literalne stringove
    StringPart* sp1 = makeStringPart(w1, strlen(w1));
    StringPart* sp2 = makeStringPart(w2, strlen(w2));
    StringPart* sp3 = makeStringPart(w3, strlen(w3));

    // Napravi MagicVector za recenice za svaku rec (upotrebi printStringPart za print recenica)
    MagicVector* sentences1 = makeMagicVector(cmpStringPart, printStringPart);
    MagicVector* sentences2 = makeMagicVector(cmpStringPart, printStringPart);
    MagicVector* sentences3 = makeMagicVector(cmpStringPart, printStringPart);

    // Recenice za test
    char *sent1_1 = "This is sentence one.";
    char *sent1_2 = "Last test sentence.";
    char *sent1_3 = "Another sentence here.";

    // Recenice za hello
    char *sent2_1 = "Hello world!";
    char *sent2_2 = "Hello again.";

    // Recenice za apple
    char *sent3_1 = "Apple pie is delicious.";
    char *sent3_2 = "I like apple juice.";

    // Ubaci recenice u sentences1
    insertSorted(sentences1, makeStringPart(sent1_1, strlen(sent1_1)));
    insertSorted(sentences1, makeStringPart(sent1_2, strlen(sent1_2)));
    insertSorted(sentences1, makeStringPart(sent1_3, strlen(sent1_3)));

    // Ubaci recenice u sentences2
    insertSorted(sentences2, makeStringPart(sent2_1, strlen(sent2_1)));
    insertSorted(sentences2, makeStringPart(sent2_2, strlen(sent2_2)));

    // Ubaci recenice u sentences3
    insertSorted(sentences3, makeStringPart(sent3_1, strlen(sent3_1)));
    insertSorted(sentences3, makeStringPart(sent3_2, strlen(sent3_2)));

    // Napravi WordAndSentences objekte
    WordAndSentences* ws1 = makeWordAndSentences(sp1, sentences1);
    WordAndSentences* ws2 = makeWordAndSentences(sp2, sentences2);
    WordAndSentences* ws3 = makeWordAndSentences(sp3, sentences3);

    // Ubaci u vector (ubacuje sortirano)
    insertSorted(wordsVec, ws1);
    insertSorted(wordsVec, ws2);
    insertSorted(wordsVec, ws3);

    // Ispisi ceo vector
    printf("=== Svi WordAndSentences u MagicVector ===\n");
    printMagicVector(NULL, wordsVec, NULL);

    // Test cmpWordAndSentences direktno
    printf("\nTest cmpWordAndSentences:\n");
    int cmpRes = cmpWordAndSentences(ws1, ws2);
    printf("cmp(ws1, ws2) = %d (expect >0 because 'test' > 'hello' je false, pa zapravo veci)\n", cmpRes);

    cmpRes = cmpWordAndSentences(ws3, ws2);
    printf("cmp(ws3, ws2) = %d (expect <0 because 'apple' < 'hello')\n", cmpRes);

    // Oslobodi sve
    for (int i = 0; i < wordsVec->sz; i++) {
        freeWordAndSentences((WordAndSentences**)&wordsVec->data[i]);
    }
    free(wordsVec->data);
    free(wordsVec);

    printf("\nSvi podaci uspešno oslobođeni.\n");

}

void testMagicVector(){
    testMagicVectorLowerBoundStringParts();
    printf("\n\n");
    test2();
    printf("\n\n");
    test3();
}