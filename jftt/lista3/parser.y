%{
#include <stdio.h>

int yylex();
void yyerror(const char *s);

%}

%token IDENT
%token NUMBER
%token FUNC
%token LPAR
%token RPAR
%token LCURLY
%token RCURLY

%start program

%%
program: functions {printf("program -> functions\n");}
functions: functions function {printf("functions -> functions function\n");} | %empty {printf("functions -> empty\n");}
function: FUNC IDENT LPAR RPAR LCURLY RCURLY {printf("function -> FUNC IDENT LPAR RPAR LCURLY RCURLY\n");}

%%
int main(void) {
    // func function_name() {

    // }
    yyparse();
}

void yyerror(const char *s) {
    printf("Error: %s \n", s);
}