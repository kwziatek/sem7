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
[0-9]+  {yylval.num_val = (int) strtoll(yytext, (char **)NULL, 10); return NUMB; }  /* wywali się dla yytext = 0* */
"+"     {return PLUS;}
"-"     {return MINU;}
"*"     {return MULT;}
"/"     {return DIVI;}
"^"     {return POWE;}
"("     {return LPAR;}
")"     {return RPAR;}
[ \t]   {}
\n      {return '\n';}
[a-z]+  { return ERRO;}
#[^\n]* { }
%%

int yywrap(void) {
    return 1;
}