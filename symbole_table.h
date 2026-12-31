#ifndef SYMBOL_TABLE_H
#define SYMBOL_TABLE_H

typedef enum {
    TYPE_INCONNU = 0,
    TYPE_ENTIER,
    TYPE_REEL
} VarType;

typedef enum{
    VAR,
    CONST,
} SymbolNature;

typedef struct Symbol{
    char *name;
    SymbolNature nature;
    VarType type;
    int scope;
    struct Symbol *next;
} Symbol;

// #define MAX_SYMBOLES 256

// typedef struct {
//   Symbole tab[MAX_SYMBOLES];
//   int nb;
// } TableSymboles;

void symtab_init(void);
int symtab_insert(const char *name, SymbolNature nature, VarType type, int scope, int line);
Symbol *symtab_lookup(const char *name);
const char *type_to_str(VarType t);
void symtab_print(void);
void symtab_free(void);

#endif