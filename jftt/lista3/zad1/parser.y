%{
#include <stdio.h>

int yylex();
void yyerror(const char *s);

%}

%union{
    int num_val;
    char *op_val;
}

%define parse.error verbose

%start program

%token <num_val> NUMB
%token PLUS
%token MINU
%token MULT
%token DIVI
%token POWE
%token LPAR
%token RPAR
%token ERRO

%left PLUS MINU
%left MULT DIVI
%right POWE

%%
program:
    exprs;

exprs:
    %empty            /* warunek bazowy: 0 wyrażeń (pusty plik) */
  | exprs expr '\n'   { printf("\n"); }
  | exprs '\n'        /* pozwala na puste linie w pliku */
  ;

expr:
    NUMB              { printf("%d ", $1); }
  | expr PLUS expr    { printf("+ "); }
  | expr MINU expr    { printf("- "); }
  | expr MULT expr    { printf("* "); }
  | expr DIVI expr    { printf("/ "); }
  | expr POWE expr    { printf("^ "); }
  | LPAR expr RPAR
  ;
%%

int main(void) {
    yyparse();
}

void yyerror(const char *s) {
    printf("Błąd");
}