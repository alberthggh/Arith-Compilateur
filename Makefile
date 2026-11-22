compilateur: parser.tab.c lex.yy.c
	gcc parser.tab.c lex.yy.c -o compilateur

parser.tab.c: parser.y
	bison -d parser.y

lex.yy.c: lexer.l
	flex lexer.l

clean:
	rm -f parser.tab.c parser.tab.h lex.yy.c compilateur