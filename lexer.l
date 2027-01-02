%{
#include "parser.tab.h"
int ligne = 1;
%}

%option noyywrap
%option yylineno

/* Règles */
[ \t\r]+            { /* ignorer espaces */ }
\n                  { ligne++; }
"Algorithme"        { return ALGO; }
"Variables"         { return VARIABLES; }
"Debut"             { return DEBUT; }
"Fin"               { return FIN; }
[a-zA-Z_][a-zA-Z0-9_]* { yylval.str = strdup(yytext); return ID; }
[0-9]+              { yylval.num = atoi(yytext); return NB; }
"="                 { return '='; }
";"                 { return ';'; }
":"                 { return ':'; }
"+"|"-"|"*"|"/"     { return yytext[0]; }

/* Erreur lexicale (F02) */
.                   { printf("Erreur ligne %d : caractere interdit '%s'\n", yylineno, yytext); exit(1); }