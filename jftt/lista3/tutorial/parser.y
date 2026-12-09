%{
#include <stdio.h>

int yylex();
void yyerror(const char *s);

%}

%union {
    char *op_val;
}

%define parse.error verbose

%token <op_val> IDENT
%token <op_val> NUMBER
%token FUNC
%token LPAR
%token RPAR
%token LCURLY
%token RCURLY
%token PRINT
%token SEMICOLON

%start program

%%
program: functions {printf("program -> functions\n");}
functions: functions function {printf("functions -> functions function\n");} | %empty {printf("functions -> empty\n");}
function: FUNC IDENT LPAR RPAR LCURLY statements RCURLY {printf("function -> FUNC IDENT LPAR RPAR LCURLY statements RCURLY\n");} 

statements: statements statement {printf("statements -> statements statement\n");}
            | %empty {printf("statements -> empty\n");}
statement: PRINT LPAR variable RPAR SEMICOLON {printf("statement -> PRINT LPAR variable RPAR SEMICOLON\n");}
variable: NUMBER {printf("variable -> NUMBER %s\n", $1);}
            | IDENT {printf("variable -> IDENT %s\n", $1);}


%%
int main(void) {
    // func function_name() {

    // }
    yyparse();
}

void yyerror(const char *s) {
    printf("Error: %s \n", s);
}