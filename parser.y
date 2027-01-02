%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int yylex(void);
void yyerror(const char *s);
%}

%union {
    char *str;
    int num;
}

%token ALGO VARIABLES DEBUT FIN
%token <str> ID
%token <num> NB

%left '+' '-'
%left '*' '/'

%%

programme:
    ALGO ID DEBUT corps FIN ';' { printf("VALIDE\n"); return 0; }
;

corps:
    /* vide */
    | instruction corps
;

instruction:
    ID '=' NB ';'
;

%%

void yyerror(const char *s) {
    printf("Erreur de syntaxe ligne %d : %s\n", yylineno, s);
    exit(1);
}

int main(void) {
    yyparse();
    return 0;
}