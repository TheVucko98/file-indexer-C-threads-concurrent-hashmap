#include  <stdio.h>
#include "helperFunctions.h"
#include "stringPart.h"


int main(){
    char str[] = "aca";
   StringPart* sp = makeString(str,3);

   printStringPart(sp);
}