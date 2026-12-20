#ifndef NAMETABLE_H
#define NAMETABLE_H

#include <stdio.h>
#include <string.h>
#include <assert.h>

const size_t MAX_VARS = 256;

struct var_info_t {
    const char *name;
    int address;
};

struct nametable_t {
    var_info_t vars[MAX_VARS];
    size_t size;
};

nametable_t nametable = {};

int NameTableFind(const nametable_t *table, const char *name) {
    assert(table != NULL);
    assert(name != NULL);

    for (size_t i = 0; i < table->size; i++) {
        if (strcmp(table->vars[i].name, name) == 0) {
            return table->vars[i].address;
        }
    }
    return -1;
}

int NameTableAdd(nametable_t *table, const char *name) {
    assert(table != NULL);
    assert(name != NULL);

    if (NameTableFind(table, name) != -1) {
        printf("SemanticError, variable \"%s\" is already declared!\n", name);
        return -1;
    }
    if (table->size >= MAX_VARS) {
        printf("SemanticError, too many variables!\n");
        return -1;
    }

    int address = (int)table->size;
    table->vars[table->size].name    = name;
    table->vars[table->size].address = address;
    table->size++;

    return address;
}

#endif