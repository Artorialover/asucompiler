#include "defs.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define extern_
#include "data.h"
#undef extern_
#include "decl.h"
#include <errno.h>

static void init(){
    Line=1;
    Putback='\n';
}

static void usage(char *prog){
    fprintf(stderr, "Usage: %s infile\n",prog);
    exit(1);
}

char *tokstr[] = { "+", "-", "*", "/", "intlit" };

static void scanfile(){
    struct token T;
    while (scan(&T)) {
        printf("Token %s",tokstr[T.token]);
        if(T.token==T_INTLIT){
            printf("Value %d",T.intvalue);
        }
        printf("\n");
    }
}

void main(int argc, char *argv[]){
    struct ASTnode *n;
    if(argc!=2){

    }
    init();
    if((Infile=fopen(argv[1], "r"))==NULL){
        fprintf(stderr,"Unalbe to open  %s: %s\n",argv[1],strerror(errno));
        exit(1);
    }
    // scanfile();
    scan(&Token);			// Get the first token from the input
    n = binexpr();		// Parse the expression in the file
    printf("%d\n", interpretAST(n));	// Calculate the final result
    exit(0);
}