TARGETS=prog

all: $(TARGETS)

prog: lexer.l parser.y
	bison -d -t -v parser.y
	flex lexer.l
	g++ lex.yy.c parser.tab.c -lfl

clean:
	rm lex.yy.c parser.output parser.tab.h parser.tab.c a.out