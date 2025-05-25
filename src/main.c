#include  <stdio.h>

#include "testMagicVector.h"

#include "fileAndSentences.h"
#include "concurrentHashMap.h"
#include "vectorMapsForIndexedFiles.h"

VectorMapForIndexedFiles* globalVM = NULL;

typedef struct {
    char filename[256];
} ThreadArg;

void* index_file_thread(void* arg) {
    if (globalVM == NULL) {
        globalVM = makeVectorMapForIndexedFiles();
    }
    ThreadArg* t = (ThreadArg*)arg;
    MapH* map = allocMap(t->filename);
    if (!map) {
        printf("\nCant index \" %s \"There is no such file !\n", t->filename);

    }else {
        insertNewMapAtTheEndOfVectorMapForIndexedFiles(globalVM, map); // Ovo ovde
        // jer tekst kaze da zeli i da na pola indexirane fajlove serach takodje
        // serach ce uzimati samo mape koje su dodate u trenutku kada radi serach,
        // jer lock radi na sekundu da procita sz

        indexFileAndWriteInfoIntoMapUsingNumberOfThreads(map, 4);

        printf("\nIndexing of file  \" %s \" done ! \n",t->filename);

        free(t);
    }

    return NULL;
}

void mIndext() {




        char filename[256];
        printf("Insert file name for indexing ( file has to be in data folder ) or insert \" menu \" if you want to go back to main menu :\n ");
        scanf("%255s", filename);

        if (strcmp(filename, "menu") == 0) {
            return;
        }

        ThreadArg* arg = malloc(sizeof(ThreadArg));
        strcpy(arg->filename, filename);

        pthread_t thread;
        pthread_create(&thread, NULL, index_file_thread, arg);






}


void mSeracht() {
    if (globalVM == NULL) {
        printf("\nYou need to call index command for atleast 1 file !!! \n");
        return;
    }
    char searchWord[100];
    printf("Insert word for search : ");
    scanf("%99s", searchWord);
    printf("%s\n", searchWord);
    StringPart* sp = makeStringPart(searchWord,strlen(searchWord));
        if (inCensoredWords(censoredWords,sp)) {
        printf("\n This word is censored !\n");
    }else {
        MagicVector* result = returnWordsAndSentencesPerMapInVectorOfMapsSortedDescendingByOccur(globalVM, searchWord);
        printMagicVector(NULL, result, NULL);
        freeMagicVector(&result, freeWordAndSentencesAdapter);
    }
    void * vsp = sp; // Ne mora, nego okruzenje baca warning, iako ja unutar  free vracam u StringPart**
    freeStringPart(&vsp);

}



int main(int argc,char** argv){
    if (argc == 2) {
        if (strcmp(argv[1],"censored.txt") == 0) {
            loadCensoredWords();
        }
        printCensoredWords();
    }




    char command[20];

    while (1) {
        printf("\nInsert command (index, search, stop): ");
        scanf("%19s", command);

        if (strcmp(command, "index") == 0) {
            mIndext();
        } else if (strcmp(command, "search") == 0) {
            mSeracht();
        } else if (strcmp(command, "stop") == 0) {
            printf("End of program.\n");
            break;
        } else {
            printf("Unknown command.\n");
        }
    }












    freeVectorMapForIndexedFiles(&globalVM);
    if (argc == 2) {
        if (strcmp(argv[1],"censored.txt") == 0) {
            freeCensoredWords();
        }
    }

    return 0;
}