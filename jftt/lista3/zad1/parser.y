%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define P 1234577LL

int yylex();
void yyerror(const char *s);

long long mod(long long a) {
    long long r = a % P;
    return r < 0 ? r + P : r;
}

long long mod_pow(long long base, long long exp) {
    long long res = 1;
    base = mod(base);
    while (exp > 0) {
        if (exp % 2 == 1) res = mod(res * base);
        base = mod(base * base);
        exp /= 2;
    }
    return res;
}

long long mod_inv(long long a) {
    return mod_pow(a, P - 2);
}

/* Pomocnicze funkcje do sklejania napisów ONP */
char* fmt_num(long long v) {
    char buf[32];
    snprintf(buf, sizeof(buf), "%lld", v);
    return strdup(buf);
}

char* fmt_op(char *a, char *b, const char *op) {
    size_t len = strlen(a) + strlen(b) + strlen(op) + 3;
    char *res = (char *)malloc(len);
    snprintf(res, len, "%s %s %s", a, b, op);
    free(a);
    free(b);
    return res;
}
%}

%union {
    long long num_val;
    struct {
        long long val;
        char *rpn;
    } node;
}

%define parse.error verbose

%start program

%token <num_val> NUMB
%token PLUS MINU MULT DIVI POWE LPAR RPAR ERRO

%type <node> expr

%left PLUS MINU
%left MULT DIVI
%right UMINUS
%right POWE

%%
program:
    exprs
    ;

exprs:
    %empty
  | exprs expr '\n'   {
                        printf("%s\nWynik: %lld\n", $2.rpn, mod($2.val));
                        free($2.rpn);
                      }
  | exprs '\n'
  | exprs error '\n'  { yyerrok; }
  ;

expr:
    NUMB                    {
                                $$.val = mod($1);
                                $$.rpn = fmt_num($$.val);
                            }
  | MINU expr %prec UMINUS  {
                                $$.val = mod(-$2.val);
                                /* Jeśli pod spodem była pojedyncza liczba lub podwyrażenie,
                                   zamieniamy jego reprezentację na zredukowaną wartość modulo P,
                                   albo traktujemy jako 0 <expr> - dla złożonych wyrażeń: */
                                free($2.rpn);
                                $$.rpn = fmt_num($$.val);
                            }
  | expr PLUS expr          {
                                $$.val = mod($1.val + $3.val);
                                $$.rpn = fmt_op($1.rpn, $3.rpn, "+");
                            }
  | expr MINU expr          {
                                $$.val = mod($1.val - $3.val);
                                $$.rpn = fmt_op($1.rpn, $3.rpn, "-");
                            }
  | expr MULT expr          {
                                $$.val = mod($1.val * $3.val);
                                $$.rpn = fmt_op($1.rpn, $3.rpn, "*");
                            }
  | expr DIVI expr          {
                                if (mod($3.val) == 0) {
                                    free($1.rpn);
                                    free($3.rpn);
                                    yyerror("Dzielenie przez zero w GF(1234577)");
                                    YYERROR;
                                } else {
                                    $$.val = mod($1.val * mod_inv($3.val));
                                    $$.rpn = fmt_op($1.rpn, $3.rpn, "/");
                                }
                            }
  | expr POWE expr          {
                                if ($3.val < 0) {
                                    $$.val = mod_pow(mod_inv($1.val), -$3.val);
                                } else {
                                    $$.val = mod_pow($1.val, $3.val);
                                }
                                $$.rpn = fmt_op($1.rpn, $3.rpn, "^");
                            }
  | LPAR expr RPAR          { $$ = $2; }
  ;
%%

int main(void) {
    yyparse();
    return 0;
}

void yyerror(const char *s) {
    printf("Błąd: %s\n", s);
}