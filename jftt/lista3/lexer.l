    /*sekcja definicji*/
%{
#include <stdio.h>
#include "parser.tab.h"
%}

%%
    /*sekcja reguł*/
"func"  {return FUNC;}
"("     {return LPAR;}
")"     {return RPAR;}
"{"     {return LCURLY;}
"}"     {return RCURLY;}
[0-9]+  {return NUMBER;}
[a-z]+  {return IDENT;}
[ \t\n] {}

%%
    /*sekcja kodu*/
int yywrap(void) {
    return 1;
}