#include "wordAndSenteces.h"

WordAndSentences* makeWordAndSentences(StringPart* word, MagicVector* sentences){
        WordAndSentences* ws = (WordAndSentences*) malloc(sizeof(WordAndSentences));
        if(!ws){
                return NULL;
        }
        if(!word || !sentences){
                free(ws);
                return NULL;
        }
        ws->word = word;
        ws->sentences = sentences;
        return ws;
}

void printWordAndSentences(void* textBeforeString,void* wsp,void* textAterString){
        if(!wsp){
                return;
        }
        WordAndSentences* ws = (WordAndSentences*) wsp;
        char* newLine = "\n";
        printf("                        Word and sentences in which it appears : \n");
        printf("Word : \n");
        printStringPart("       ",ws->word, newLine);
        printf("sentences : \n");
        printMagicVector(NULL,ws->sentences,NULL);
        printf("                                                \n");
}
void freeWordAndSentencesAdapter(void **data) {
    freeWordAndSentences((WordAndSentences**)data);
}

void freeWordAndSentences(WordAndSentences** ws){
        if(!ws || !*ws){
                return;
        }
        freeStringPart((void**)&(*ws)->word);
        freeMagicVector(&(*ws)->sentences,freeStringPart);
        *ws = NULL;
}

int cmpWordAndSentences(void* l, void *d){
        StringPart* ls = ((WordAndSentences*)l)->word;
        StringPart* ds = ((WordAndSentences*)d)->word;

        // printStringPart(NULL,ls,NULL);
        // printStringPart(NULL,ds,NULL);
        return cmpStringPart(ls,ds);
}

WordAndSentences* makeWordAndSentencesAndAlloc(char* word, int wordLen, char* firstSentence, int sentenceLen) {
    if (!word || wordLen <= 0 || !firstSentence || sentenceLen < 0) {
        return NULL;
    }

    MagicVector* sentences = makeMagicVector(cmpStringPart, printStringPart);
    if (!sentences) {
        return NULL;
    }

    StringPart* wordPart = makeStringPart(word, wordLen);
    if (!wordPart) {
        freeMagicVector(&sentences, freeStringPart);
        return NULL;
    }

    if(sentenceLen > 0){
        StringPart* sentencePart = makeStringPart(firstSentence, sentenceLen);
        if (!sentencePart) {
                freeMagicVector(&sentences, freeStringPart);
                freeStringPart((void **)&wordPart);
                return NULL;
        }

        insertSorted(sentences, sentencePart);
    }

    WordAndSentences* ws = makeWordAndSentences(wordPart, sentences);
    if (!ws) {
        freeMagicVector(&sentences, freeStringPart);
        freeStringPart((void **)&wordPart);
         // sentences cisti i sentence
        return NULL;
    }

    return ws;
}