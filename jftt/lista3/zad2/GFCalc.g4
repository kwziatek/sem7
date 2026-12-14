grammar GFCalc;

program
    : line* EOF
    ;

line
    : expr '\n'       # ExprLine
    | '\n'            # EmptyLine
    ;

expr
    : <assoc=right> expr '^' expr   # PowExpr
    | '-' expr                      # UnaryMinusExpr
    | expr op=('*' | '/') expr      # MulDivExpr
    | expr op=('+' | '-') expr      # AddSubExpr
    | '(' expr ')'                  # ParensExpr
    | NUMB                          # NumberExpr
    ;

NUMB    : [0-9]+ ;
COMMENT : '#' ~[\r\n]* -> skip ;
WS      : [ \t\r]+ -> skip ;
NEWLINE : '\n' ;
ERRO    : . ; // Przechwytuje nieznane znaki (np. litery) jako token błędu dla parsera