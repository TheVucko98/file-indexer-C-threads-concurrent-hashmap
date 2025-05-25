#include  <stdio.h>

#include "wordAndSenteces.h"
#include "magicVector.h"
#include "testMagicVector.h"

#include <ctype.h>

#include "concurrentHashMap.h"
#include "fileAndSentences.h"
#include <stdlib.h>
#include "vectorMapsForIndexedFiles.h"
#include "bucket.h"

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



void test2(int (*cmp)(void*l,void*d)){
    printf("\n-------------test2-----------\n");
    char testWord[] = "test";
    char sentence1[] = "This is sentence one._0";
    char sentence2[] = "Another sentence here._1";
    char sentence3[] = "Last test sentence._2";

    // Napravi StringPart za rec
    StringPart* wordPart = makeStringPart(testWord, strlen(testWord));

    // Napravi MagicVector za reci (sentences), koristi cmp i print za StringPart
    MagicVector* sentences = makeMagicVector(cmp, printStringPart);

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

      Bucket* wordsVec = makeBucket();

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
    insertSorted(wordsVec->words, ws1);
    insertSorted(wordsVec->words, ws2);
    insertSorted(wordsVec->words, ws3);

    // Ispisi ceo vector
    printBucket(wordsVec);

    // Test cmpWordAndSentences direktno
    printf("\nTest cmpWordAndSentences:\n");
    int cmpRes = cmpWordAndSentences(ws1, ws2);
    printf("cmp(ws1, ws2) = %d (expect >0 because 'test' > 'hello' je false, pa zapravo veci)\n", cmpRes);

    cmpRes = cmpWordAndSentences(ws3, ws2);
    printf("cmp(ws3, ws2) = %d (expect <0 because 'apple' < 'hello')\n", cmpRes);

    // Oslobodi sve
    freeBucket(&wordsVec);

    printf("\nSvi podaci uspešno oslobođeni.\n");

}

void test4() {
    printf("\n------------test4-----------\n");
    Bucket* bucket = makeBucket();
    if (!bucket) {
        return;
    }
    char * reci = "pas, pas, macka, macka, auto, auto, voda, voda, knjiga, knjiga, "
"kafa, kafa, riba, riba, krov, krov, dom, dom, vetar, vetar";
    char * recenice =
    "Pas laje noću. Pas voli kost. "
    "macka pije mleko. macka se igra. "
    "Auto je brz. Auto stoji vani. "
    "Voda je bistra. Voda teče nizbrdo. "
    "Knjiga je stara. Knjiga ima slike. "
    "Kafa miriše lepo. Kafa greje zimi. "
    "Riba pliva tiho. Riba skače visoko. "
    "Krov je crven. Krov curi kišu. "
    "Dom je miran. Dom ima prozor. "
    "Vetar duva jako. Vetar nosi lišće.";
    for (int i = 0,j = 0; i < strlen(reci) && j <strlen(recenice);  ) {
        int wlen = 0;
        char * word = reci + i;
        while (i < strlen(reci) && reci[i] != ',') {
            wlen++;
            i++;
        }
        int slen = 0;
        char * sent = recenice + j;
        while (j < strlen(recenice) &&  recenice[j] != '.' ) {
            slen++;
            j++;
        }
        j++;slen++;
        insertIntoBucket(bucket,word,wlen,sent,slen);
        i += 2;
        j += 1;
    }

    printBucket(bucket);

    freeBucket(&bucket);
}
// Napravi niz recnica iz fajla
// Ubaci u mapu
// Nadji zeljenu rec u mapi
void test5(char* relativePath, char* tword) {
    printf("\n------------test5-----------\n");

    char* fileName = relativePath;
    fileAndSentences* fs =createFileAndSentences(fileName);
    // StringPart* sp;
    //  for (int i = 0; i < fs->arrayOfSentences->sz; ++i) {
    //       sp = (StringPart*) getDataAtIndex(fs->arrayOfSentences,i);
    //      printStringPart(NULL,sp,NULL);
    //  }
    printf("Mapa krece : \n");
    MapH* m = allocMap(fileName);
    char* wordStart = NULL;
    int wlen = 0;
    for (int i = 0; i < numberOfSentencesInFSstructure(fs); ++i) {
        StringPart* sp=(StringPart*)getDataAtIndex(fs->arrayOfSentences,i);
        int ind = 0;
        int end = ind;
        while (!isEndOfSentence(sp->stringStart[end])) {
            if (sp->stringStart[end] == ' ') {
                wordStart = sp->stringStart+ind;
                wlen = end-ind;
                while (wlen > 0 && !isalnum(wordStart[wlen-1])) {
                    wlen--;
                }
                if (wlen != 0) {

                    insertIntoMap(m,wordStart , wlen,sp->stringStart,sp->len);
                }

                ind = end;
                while (!isEndOfSentence(sp->stringStart[ind]) && sp->stringStart[ind] == ' ') {
                    ind++;
                }
                end = ind;
            }else {
                end++;
            }
        }
        wordStart = sp->stringStart+ind;
        wlen = end-ind;
        // Skidanje , i slicnih cuda sa kraja, zelim bez "rec, ili rec: itd" samo "rec"

        while (wlen > 0 && !isalnum(wordStart[wlen-1])) {
            wlen--;
        }
        if (wlen == 0) {
            continue;
        }
        insertIntoMap(m,wordStart , wlen,sp->stringStart,sp->len);

    }
   WordAndSentences* ws =findWordAndSentencesInMap(m,tword);
    if (ws == NULL) {
        printf("Word : %s, occurs : 0 times\n\n", tword);
    }else {
        printWordAndSentences("!!",ws,NULL);
        freeWordAndSentences(&ws);
    }
   freeMap(&m);
    freeFileAndSentences(&fs);
   printf("m adress after free = %p\n",m);
   printf("fs adress after free = %p\n",fs);
}
// Isto ko test 6 samo sto sa nitima
void test6(char* relativePath, char* tword) {
    printf("\n------------test6-----------\n");
    MapH* m = allocMap(relativePath);
    indexFileAndWriteInfoIntoMapUsingNumberOfThreads(m,4);
    WordAndSentences* ws =findWordAndSentencesInMap(m,tword);
    if (ws == NULL) {
        printf("Word : %s, occurs : 0 times\n\n", tword);
    }else {
        printWordAndSentences("!!",ws,NULL);
        freeWordAndSentences(&ws);
    }

    freeMap(&m);
    printf("adress of Map should be NULL : %p\n", m);
}



void test7( char* tword) {
    printf("\n------------test7-----------\n");
    int n = 6;
    int threadNumer = 4;
    MagicVector* m = makeMagicVector(minusJedan,printStringPart); // Njegove mape cisti niz mapa vm
    char word[] = "file1.txt";
    for (int i = 0; i < n; ++i) {

        insertSorted(m,allocMap(word));
        word[4]++;
    }
    for (int i = 0; i < n; ++i) {
        indexFileAndWriteInfoIntoMapUsingNumberOfThreads(getDataAtIndex(m,i),threadNumer);
    }
    VectorMapForIndexedFiles* vm = makeVectorMapForIndexedFiles();
    for (int i = 0; i < n; ++i) {
        insertNewMapAtTheEndOfVectorMapForIndexedFiles(vm,getDataAtIndex(m,i));
    }
    MagicVector* mws = returnWordsAndSentencesPerMapInVectorOfMapsSortedDescendingByOccur(vm,tword);
    printMagicVector(NULL,mws,NULL);

    freeMagicVector(&mws,freeWordAndSentencesAdapter);
    freeMagicVector(&m,NULL);
    freeVectorMapForIndexedFiles(&vm);
}

void testMagicVector(){
    censoredWords = makeMagicVector(cmpStringPart, printStringPart);
    char path[256];
    char* censW = "censored.txt";
    makeAbsolutePathNoMatterIDE(censW, path,sizeof(path));
    char* content;
    readFileinBuffer(&content,path);

    printf("%s\n",content);
    char* startWord = content;
    int indexStart = 0;
    int indexEnd = 0;
    while (content[indexEnd] != '\0') {
        if (content[indexEnd] == ' ') {
            StringPart* sp = makeStringPart(startWord,indexEnd-indexStart);
            insertSorted(censoredWords,sp);
            while (content[indexEnd] != '\0' && content[indexEnd] == ' ') {
                indexEnd++;
            }
            indexStart = indexEnd;
            startWord = content + indexStart;
        }else {
            indexEnd++;
        }
    }
    StringPart* sp = makeStringPart(startWord,indexEnd-indexStart);
    insertSorted(censoredWords,sp);
    printMagicVector(NULL,censoredWords,NULL);
    // testMagicVectorLowerBoundStringParts();
    // printf("\n\n");
    // test2(jedan);
    // test2(minusJedan);
    // test2(cmpStringPart);
    // printf("\n\n");
    // test3();
    // printf("\n\n");
    // test4();
    // printf("\n");
    // test5("file4.txt","dinosaur");
    // printf("\n");
    // test6("file4.txt","dinosaur");
    // test6("file3.txt","dinosaur");
    test7("dinosaur");
}