#include "wordAndSenteces.h"

WordAndSentences* makeWordAndSentences(StringPart* word, MagicVector* sentences){
        WordAndSentences* ws;
        ws = (WordAndSentences*) malloc(sizeof(WordAndSentences));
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
        printf("----------------Word and sentences in which it appears : \n");
        printf("Word : \n");
        printStringPart("       ",ws->word, newLine);
        printf("sentences : \n");
        printMagicVector("       ",ws->sentences,newLine);
        printf("------------------------------------------------\n");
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

        