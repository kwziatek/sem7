    /*sekcja definicji*/
%{
#include <stdio.h>
#include "parser.tab.h"

char *create_string(char *value, int length) {
    char *return_value = new char[length + 1];
    strcpy(return_value, value);
    return return_value;
}
%}

%%
    /*sekcja reguł*/
"print" {return PRINT;}
";"     {return SEMICOLON;}
"func"  {return FUNC;}
"("     {return LPAR;}
")"     {return RPAR;}
"{"     {return LCURLY;}
"}"     {return RCURLY;}
[0-9]+  {yylval.op_val = create_string(yytext, yyleng); return NUMBER;}
[a-z]+  {yylval.op_val = create_string(yytext, yyleng); return IDENT;}
[ \t\n] {}

%%
    /*sekcja kodu*/
int yywrap(void) {
    return 1;
}