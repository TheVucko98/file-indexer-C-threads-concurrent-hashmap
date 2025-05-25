#define _POSIX_C_SOURCE 200112L
#include <limits.h>
#include <unistd.h>
#include "helperFunctions.h"
#include <stdio.h>

#include <stdbool.h>

#include "fileAndSentences.h"


bool isComposite[MAX_NUMBER_BUCKETS +1]; // false znači prost
bool isSieveInitialized = false;
void initSieve() {
    for (int i = 2; i * i <= MAX_NUMBER_BUCKETS; ++i) {
        if (!isComposite[i]) {
            for (int j = i * i; j <= MAX_NUMBER_BUCKETS; j += i)
                isComposite[j] = true;
        }
    }
    isSieveInitialized = true;
}

int nextPrime(int n) {
    if (n < 2) return 2;
    for (int i = n; i <= MAX_NUMBER_BUCKETS; ++i) {
        if (!isComposite[i]) return i;
    }
    return -1; // izvan granice
}






char* copyStringAndAllocateIt(const char* s,unsigned long maxSz){
    unsigned len = strlen(s);
    if(len > maxSz){
        len = maxSz;
    }
    //
    char* str =( char*) malloc((len+1)*sizeof (char));
    if(!str){
        return  NULL;
    }
    memcpy(str,s,len);
    str[len] = '\0';

    return str;
}

int isEndOfSentence(char c) {
    if (c == '.' || c == '!' || c == '?') {
        return 1;
    }
    return 0;
}
int jedan(void*l,void*d) {
    return 1;
}
int minusJedan(void*l,void*d) {
    return -1;
}
long getFileSize(const char* fileName) {
    struct stat st;
    char cwd[256];
getcwd(cwd, sizeof(cwd));
//printf("cwd = %s\n", cwd);

    if (stat(fileName, &st) == 0) {
        return st.st_size; // veličina fajla u bajtovima
    }
    
    return -1;
}

char* censoredWordsContent;
// 0 uspesno
// -1 neuspesno
int loadCensoredWords() {
    censoredWords = makeMagicVector(cmpStringPart, printStringPart);
    if (censoredWords == NULL) {
        return -1;
    }
    char path[256];
    char* censW = "censored.txt";
    makeAbsolutePathNoMatterIDE(censW, path,sizeof(path));

    readFileinBuffer(&censoredWordsContent,path);

    //printf("%s\n",content);
    char* startWord = censoredWordsContent;
    int indexStart = 0;
    int indexEnd = 0;
    while (censoredWordsContent[indexEnd] != '\0') {
        if (censoredWordsContent[indexEnd] == ' ') {
            StringPart* sp = makeStringPart(startWord,indexEnd-indexStart);
            insertSorted(censoredWords,sp);
            while (censoredWordsContent[indexEnd] != '\0' && censoredWordsContent[indexEnd] == ' ') {
                indexEnd++;
            }
            indexStart = indexEnd;
            startWord = censoredWordsContent + indexStart;
        }else {
            indexEnd++;
        }
    }
    StringPart* sp = makeStringPart(startWord,indexEnd-indexStart);
    insertSorted(censoredWords,sp);



    return 0;
}

void printCensoredWords() {
    if (censoredWords->sz > 0) {
        printf("Program was started with censored words : \n");
        printf("\n   %s  \n",censoredWordsContent);
    }else {
        printf("Censored words are not loaded!\n");
    }

}


void freeCensoredWords() {

    freeMagicVector( &censoredWords,freeStringPart);
    free(censoredWordsContent);

}

void makeAbsolutePathNoMatterIDE(const char* fname, char* buf, size_t bufsize) {
    char cwd[PATH_MAX];
    if (getcwd(cwd, sizeof(cwd)) == NULL) {
        perror("getcwd");
        buf[0] = '\0';
        return;
    }

    // Proveravamo da li smo u cmake-build-debug folderu
    const char* build_folder = "/cmake-build-debug";
    char* found = strstr(cwd, build_folder);
    if (found && found == cwd + strlen(cwd) - strlen(build_folder)) {
        // skraćujemo cwd na roditeljski direktorijum
        *found = '\0';
    }

    snprintf(buf, bufsize, "%s/data/%s", cwd, fname);
}


// Heapsov zakon
int estimateUniqueWords(long fileSizeBytes) {
    long totalWords = fileSizeBytes / 6;
    int nbmr= (int)(20 * sqrt((double)totalWords));
    if (fileSizeBytes/(1.*nbmr) < 6) {
        nbmr = fileSizeBytes/18;
    }
    return nbmr;
}
int estimateNumberOfBuckets(const char* fileName) {
    if (!isSieveInitialized) {
        initSieve();
    }
    long fileSizeBytes = getFileSize(fileName);
    if (fileSizeBytes == -1) {
        return -1;
    }
    int uniqueWords = estimateUniqueWords(fileSizeBytes);
    int approxNumberOfUniqueWords = (int)(uniqueWords / 0.75);
    if (approxNumberOfUniqueWords >= MAX_NUMBER_BUCKETS) {
        approxNumberOfUniqueWords = MAX_NUMBER_BUCKETS;
    }else {
        approxNumberOfUniqueWords = nextPrime(approxNumberOfUniqueWords);
    }
    return approxNumberOfUniqueWords;
}
