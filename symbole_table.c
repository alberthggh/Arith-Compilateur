#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "symbol_table.h"

static Symbol *head = NULL;
extern int semantic_errors;

void symtab_init(void) { //initialiser la table de symbole
    symtab_free();
    head = NULL;
}

static Symbol *rech_in_symtab(const char *name, int scope) {  //vérifier si la variable n'avait pas encore été déclaré
    Symbol *cur = head;
    while (cur != NULL) {
        if (cur->scope == scope && strcmp(cur->name, name) == 0) {
            return cur;
        }
        cur = cur->next;
    }
    return NULL;
}

int symtab_insert(const char *name, SymbolNature nature, VarType type, int scope, int line) { // insère la variable dans la table de symbole si elle n'existe pas déja
    if (rech_in_symtab(name, scope) != NULL) {
        fprintf(stderr, "Ligne %d | SEMANTIQUE | Double declaration de '%s'\n", line, name);
        semantic_errors++;
        return 0;
    }
    Symbol *sym = (Symbol *)malloc(sizeof(Symbol));
    if (!sym) {
        perror("malloc");
        exit(2);
    }
    sym->name = strdup(name);
    sym->nature = nature;
    sym->type = type;
    sym->scope = scope;
    sym->next = head;
    head = sym;
    return 1;
}

// Symbol *symtab_lookup(const char *name) {
//     Symbol *cur = head;
//     while (cur) {
//         if (strcmp(cur->name, name) == 0) {
//             return cur;
//         }
//         cur = cur->next;
//     }
//     return NULL;
// }

const char *type_to_str(VarType t) {
    switch (t) {
        case TYPE_ENTIER: return "Entier";
        case TYPE_REEL:   return "Reel";
        default:          return "Inconnu";
    }
}

void symtab_print(void) {
    printf("\n--- Table des symboles ---\n");
    printf("%-15s %-10s %-10s %-6s\n", "Nom", "Nature", "Type", "Portee");
    Symbol *cur = head;
    while (cur) {
        printf("%-15s %-10s %-10s %-6d\n",
               cur->name,
               cur->nature,
               type_to_str(cur->type),
               cur->scope);
        cur = cur->next;
    }
}

void symtab_free(void) {
    Symbol *cur = head;
    while (cur) {
        Symbol *next = cur->next;
        free(cur->name);
        free(cur);
        cur = next;
    }
    head = NULL;
}