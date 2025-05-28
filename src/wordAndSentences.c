#include "wordAndSenteces.h"
MagicVector* censoredWords = NULL;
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
    ws->occuranceNumber = 1;
    ws->fileName = NULL;
        return ws;
}

void printWordAndSentences(void* textBeforeString,void* wsp,void*   textAterString){
        (void )textAterString;  // Ovo dodao da ucutkam warninge
        (void) textBeforeString;
        if(!wsp){
                return;
        }

        WordAndSentences* ws = (WordAndSentences*) wsp;
        if (ws->fileName != NULL) {
            printf("\n___________________________________________________________________________\n\n     \t\t\t       file :   %s   \n\n", ws->fileName);
        }
        printf("\t\t\tWord : ");

    if (ws->occuranceNumber !=0) {
        printStringPart("\t",ws->word, "");
        printf("   ( found  : %d times )\n", ws->occuranceNumber);

    }else {
        char* newLine = "\n";
        printStringPart("       ",ws->word, newLine);

    }
        printf("\n\t\t\tSentences : \n");
        printMagicVector("---->\n",ws->sentences,"\n");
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