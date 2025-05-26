#include "bucket.h"


Bucket* makeBucket(){

    Bucket* bucket = (Bucket*) malloc(sizeof(Bucket));
    if(!bucket){
        return NULL;
    }
    if (pthread_mutex_init(&bucket->lock, NULL) != 0) {
        free(bucket);
        return NULL;
    }
    MagicVector* words = makeMagicVector(cmpWordAndSentences,printWordAndSentences);
    if(!words){
        free(bucket);
        return NULL;
    }
    


    
    
    bucket->words = words;


    return bucket;

}



void insertIntoBucket(Bucket* b,char* fileWord, int wordLen, char* fristSentence, int sentenceLen){
    if (!fileWord || wordLen <= 0 || !fristSentence || sentenceLen <= 0) {
        return ;
    }
    WordAndSentences* ws = (WordAndSentences*) makeWordAndSentencesAndAlloc(fileWord,wordLen,fristSentence,sentenceLen);
    if(!ws){
        return;
    }
    pthread_mutex_lock(&b->lock);
    int i = lowerBound(b->words,ws);
    int sz = b->words->sz;
    if(i != sz && cmpWordAndSentences(b->words->data[i],(void*)ws) == 0){// Ako za tu rec vec imamo sentence
        freeWordAndSentences(&ws);
        StringPart* sentence = (StringPart*) makeStringPart(fristSentence,sentenceLen);
        if(sentence){
            ((WordAndSentences*)b->words->data[i])->occuranceNumber++;
            insertSorted(((WordAndSentences*)(b->words->data[i]))->sentences,sentence);
        }
        
    }else{
        insertSorted(b->words,ws);
    }
    pthread_mutex_unlock(&b->lock);
}

WordAndSentences* findSentencesForWordInBucket(Bucket* b,char* fileWord, int wordLen){
    if (!fileWord || wordLen <= 0 || !b ) {
        return NULL;
    }
    char* gargabe = "";
    WordAndSentences* ws = (WordAndSentences*) makeWordAndSentencesAndAlloc(fileWord,wordLen,gargabe,0);
    if(!ws){
        return NULL;
    }
    pthread_mutex_lock(&b->lock);

    int i = lowerBound(b->words,ws);
    int sz = b->words->sz;

    WordAndSentences* ret = NULL;

    if(i != sz && cmpWordAndSentences(b->words->data[i],(void*)ws) == 0){
        WordAndSentences* tmp =  b->words->data[i];
        for (int i = 0; i < tmp->sentences->sz; i++)
        {   
            StringPart* sp = (StringPart*)tmp->sentences->data[i];
            insertSorted(ws->sentences,makeStringPart(sp->stringStart,sp->len));
        }
        

    }else {
        freeWordAndSentences(&ws);
        pthread_mutex_unlock(&b->lock);
        return ret;
    }
    ws->occuranceNumber = ((WordAndSentences*)(b->words->data[i]))->occuranceNumber;
    ret = ws;
    pthread_mutex_unlock(&b->lock);
    
    

    return ret;
}


void printBucket(Bucket* b) {
    pthread_mutex_lock(&b->lock);
    printMagicVector("_________________________Bucket content : \n\n",b->words, "_________________________________________________________\n");
    pthread_mutex_unlock(&b->lock);
}
int isEmptyBucket(Bucket* bucket) {
    if (bucket->words->sz == 0) {
        return 1;
    }
    return 0;
}

void printBucketForWord(Bucket* b, char* word, int wordLen) {
    if (!b || !word || wordLen <= 0) return;

    WordAndSentences* ws = findSentencesForWordInBucket(b, word, wordLen);
    if (ws) {
        printWordAndSentences(NULL,ws,NULL);
        freeWordAndSentences(&ws);
    } else {
        printf("Word not found\n");
    }
}


void freeBucket(Bucket** bucket){
    if(!bucket || !*bucket) return;
    Bucket* b = *bucket;
    freeMagicVector(&(b->words), freeWordAndSentencesAdapter);
    pthread_mutex_destroy(&b->lock);
    free(b);
    *bucket = NULL;
}