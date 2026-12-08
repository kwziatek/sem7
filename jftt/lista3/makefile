TARGETS = zad1

all: $(TARGETS)

zad1: parser.y lexer.l
	bison -t -d -v parser.y
	flex lexer.l
	g++ lex.yy.c  parser.tab.c -lfl

clean:
	rm lex.yy.c parser.output parser.tab.h parser.tab.c a.out