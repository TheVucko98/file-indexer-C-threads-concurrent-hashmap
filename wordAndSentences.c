#include "wordAndSenteces.h"

WordAndSentences* makeWordAndSentences(StringPart* word, MagicVector* sentences){
        WordAndSentences* ws;
        ws = (WordAndSentences*) malloc(sizeof(WordAndSentences));
        if(!ws){
                return NULL;
        }
        ws->word = word;
        ws->sentences = sentences;
        return ws;
}

void printWordAndSentences(WordAndSentences* ws){
        char* newLine = "\n";
        printf("----------------Word and sentences in which it appears : \n");
        printf("Word : \n");
        printStringPart("       ",ws->word, newLine);
        printf("sentences : \n");
        printMagicVector("       ",ws->sentences,newLine);
        printf("------------------------------------------------\n");
}


void freeWordAndSentences(WordAndSentences** ws){
        free((*ws)->word);
        freeMagicVector(&(*ws)->sentences,free);
        *ws = NULL;
}

int cmpWordAndSentences(void* l, void *d){
        return cmpStringPart(((WordAndSentences*)l)->word,((WordAndSentences*)d)->word);
}

        