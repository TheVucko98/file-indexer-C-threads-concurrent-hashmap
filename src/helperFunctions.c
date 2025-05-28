#define _POSIX_C_SOURCE 200112L  // da bi getcwd radio kako treba, naso na netu
                                // Podesava koji POSIX standard koristi, ovo je 2001
                            // Ide pre svih hedera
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

int isDoubleEnter(const char *s, unsigned long i, unsigned long fileLen) {

    if ((i <= fileLen-2 &&  s[i] == '\n' && s[i+1] == '\n') ||
    (i <= fileLen-4 && s[i] == '\r' && s[i+1] == '\n' && s[i+2] == '\r' && s[i+3] == '\n')) {
        return 1;
    }
    return 0;

}


int isRightDoubleQuote(const char* s, unsigned long pos, unsigned long fileLen) {
    if (pos + 2 >= fileLen) return 0; // Nemamo dovoljno bajtova za znak
    return ( (unsigned char)s[pos] == 0xE2 &&
             (unsigned char)s[pos+1] == 0x80 &&
             (unsigned char)s[pos+2] == 0x9D );
}

const char* fakeSentenceEndings[] = {
    "Mr.", "Mrs.", "Dr.", "Ms.", "Jr.", "Sr.",
    "e.g.", "i.e.", "etc.", "vs.", "U.S.", "U.K.",
    NULL   // To know where is end of this array
};

int isFakeWord(const char* fileContent,  unsigned long ind) {

    for (int j = 0; fakeSentenceEndings[j] != NULL ; ++j) {
        unsigned long len = strlen(fakeSentenceEndings[j]);
        int same = 1;
        if (len  > ind+1) {
            continue;
        }
        for (unsigned long k = 0; k < len; ++k) {
            if (fakeSentenceEndings[j][k] != fileContent[ind + (-len+ k+1)]) {
                same = 0;
                break;
            }
        }
        if (same) {
            return 1;
        }

    }
    return 0;
}

int isRealSentenceEnd(const char* fileContent,  unsigned long* i,unsigned long  fileLen) {
    unsigned long ind = *i;
    char c  = fileContent[ind];
    int ret = 0;
    if (c == '.' || c == '!' || c == '?') {
        if (isDoubleEnter(fileContent, ind, fileLen)) { // Ovaj 2. je za ”  <<-- to cudo zauzima 3 BAJTA ali je kraj recenice ako je 2 puta enter
            ret = 1;
        }else if (isRightDoubleQuote(fileContent, ind+1, fileLen) &&isDoubleEnter(fileContent, ind+4, fileLen)) {
            // if (fileContent[ind - 6] == 'p') {
            //     char* c= (fileContent+ind -6);
            //     char *str = c;
            // }
            *i +=4;
            ret = 1;
        }else if (isFakeWord(fileContent,ind)) {
            return 0;
        }
        else {
            ret = 1;
        }
    }else if (((c != ',' && c != '-' ) && isDoubleEnter(fileContent, ind+1, fileLen) )) {
        ret = 1;
    }
    return ret;
}


int isEndOfSentence(char c) {
    if (c == '.' || c == '!' || c == '?') {

        return 1;
    }
    return 0;
}
int jedan(void* l,void* d) {
    (void)l;
    (void)d;
    return 1;
}
int minusJedan(void*   l,void*  d) {
    (void)l;
    (void)d;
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
