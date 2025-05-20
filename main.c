#include  <stdio.h>
#include "helperFunctions.h"

void f(int*x){
    *x = 7;
}
int main(){
    int x = 2;
    printf("Hello World\n");

    x = x * 2;
    f(&x);

    cprint(x);


    int y = 78;
}