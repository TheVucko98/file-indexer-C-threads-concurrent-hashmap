#include  <stdio.h>

#include "testMagicVector.h"

#include "fileAndSentences.h"
#include "concurrentHashMap.h"
#include "vectorMapsForIndexedFiles.h"

VectorMapForIndexedFiles* globalVM = NULL;

MagicVector* indexedFiles = NULL;

typedef struct {
    char filename[256];
} ThreadArg;
 
void printString(void * l, void* s, void * d) { // Wrapper jer sam tako pisao printVector da ocekuje ovakvu f-ju
    (void)l;
    (void)d;
    printf("%s", (char*)s);
}

int strcmpWrapper(void* l, void*d){// Wrapper jer sam tako pisao printVector da ocekuje ovakvu f-ju
    return strcmp((char*)l, (char*)d);
}

void* index_file_thread(void* arg) {
    if (globalVM == NULL) {
        globalVM = makeVectorMapForIndexedFiles();
        indexedFiles = makeMagicVector(strcmpWrapper,printString);
    }
    ThreadArg* t = (ThreadArg*)arg;

    int i = lowerBound(indexedFiles, t->filename);
    if (i < indexedFiles->sz && strcmp(t->filename,getDataAtIndex(indexedFiles,i)) == 0) {
        printf("\nFile  \" %s \" is already indexed ! \n", t->filename);
        return NULL;
    }



    MapH* map = allocMap(t->filename);
    if (!map) {
        printf("\n Cant index \" %s \" , there is no such file !\n", t->filename);

    }else {
        // Da ne bi 2 puta zvao za isti file
        insertSorted(indexedFiles, copyStringAndAllocateIt(t->filename,strlen(t->filename)));
        //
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

        pthread_detach(thread);




}


void mSeracht() {
    if (globalVM == NULL) {
        printf("\nYou need to call index command for atleast 1 file !!! \n");
        return;
    }
    char searchWord[100];
    printf("Insert word for search : ");
    scanf("%99s", searchWord);
   // printf("%s\n", searchWord);
    StringPart* sp = makeStringPart(searchWord,strlen(searchWord));
        if (inCensoredWords(censoredWords,sp)) {
        printf("\n This word is censored !\n");
    }else {
        MagicVector* result = returnWordsAndSentencesPerMapInVectorOfMapsSortedDescendingByOccur(globalVM, searchWord);
        if(!result || result->sz == 0){
            printf("No occurance of that word in files !\n");
        }else{
            printMagicVector(NULL, result, NULL);
            printf("\n___________________________________________________________________________\n");
            freeMagicVector(&result, freeWordAndSentencesAdapter);
        }
        
    }
    void * vsp = sp; // Ne mora, nego okruzenje baca warning, iako ja unutar  free vracam u StringPart**
    freeStringPart(&vsp);

}

void freeWrapper(void ** str){
    free(*(char**)str);
}

int main(int argc,char** argv){
    if (argc == 2) {
        if (strcmp(argv[1],"censored.txt") == 0) {
            loadCensoredWords();
            printCensoredWords();
        }else{
            printf("File that you gave is not cenosored.txt so no censored words will be loaded!\n\n");
        }
        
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










    if(indexedFiles != NULL){
        freeMagicVector(&indexedFiles,freeWrapper);
    }

    if(globalVM != NULL){
        freeVectorMapForIndexedFiles(&globalVM);
    }
    if (argc == 2) {
        if (strcmp(argv[1],"censored.txt") == 0 && censoredWords != NULL) {
            freeCensoredWords();
        }
    }

    return 0;
}
