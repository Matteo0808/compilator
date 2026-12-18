











/*

GRAMMAR V7{

    G     ::= BLOCK'$'
    BLOCK ::= '{' "mach!" {OP} "genug!" '}'
    OP    ::= A|IF ';'

    A     ::= "soldate" V ',' "rank" E
    IF    ::= "wenn" '(' E ')' ':' "dann" BLOCK ["anders" BLOCK]

    E     ::= T{['+''-']T}
    T     ::= POW{['*''/']POW}
    POW   ::= P['^'P]
    P     ::= '('E')'|V|N
    V     ::= [A-Za-z_]{A-Za-z_0-9}
    N     ::= {0-9}

}

*/












#ifndef PARSER_H
#define PARSER_H

#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

#include "DSL.h"

size_t OP_SIZE = 32;

node_t *Parsing (node_t *tokens);

node_t *GetG    (node_t *tokens, int *ptr);
node_t *GetOP   (node_t *tokens, int *ptr);
node_t *GetA    (node_t *tokens, int *ptr);
node_t *GetE    (node_t *tokens, int *ptr);
node_t *GetT    (node_t *tokens, int *ptr);
node_t *GetPOW  (node_t *tokens, int *ptr);
node_t *GetP    (node_t *tokens, int *ptr);
node_t *GetN    (node_t *tokens, int *ptr);
node_t *GetV    (node_t *tokens, int *ptr);

void SyntaxError(node_t *tokens, int ptr);
void PPrintSpaces(int number);

//==============================================================FUNCTIONS=======================================================

node_t *Parsing(node_t *tokens){
    assert(tokens != NULL);

    int ptr = 0;
    return GetG(str, &ptr);
}

node_t *GetG(node_t *tokens, int *ptr){
    assert(tokens != NULL);
    assert(ptr != NULL);

    node_t *node_root = NULL;
    node_t *node_curr = NULL;

    while(str[*ptr] != '$' && str[*ptr] != '\0'){
        node_t *node_res = GetOP(str, ptr);
        if(node_res == NULL){
            SyntaxError(str, *ptr);
            return NULL;
        }
        if(str[*ptr] != ';'){
            SyntaxError(str, *ptr);
            return NULL;
        }
        (*ptr)++;

        node_t *node_sep = _SEP(node_res, NULL);
        if(node_root == NULL){
            node_root = node_sep;
            node_curr = node_root;
        }
        else{
            node_curr->right = node_sep;
            TreeNodeLink(node_sep, node_curr, RIGHT);
            node_curr = node_curr->right;            
        }
    }
    if(str[*ptr] != '$'){
        SyntaxError(str, *ptr);
        return NULL;
    }
    (*ptr)++;

    return node_root;
}

node_t *GetOP(node_t *tokens, int *ptr){
    assert(tokens != NULL);
    assert(ptr != NULL);

    char op_name[OP_SIZE] = {};
    int len = 0;
    while((('a' <= str[*ptr] && str[*ptr] <= 'z') || ('A' <= str[*ptr] && str[*ptr] <= 'Z') ||
           ('0' <= str[*ptr] && str[*ptr] <= '9') || (str[*ptr] == '_')) && len < (OP_SIZE - 1)){
        op_name[len] = str[(*ptr)];
        len++;
        (*ptr)++;
    }
    op_name[len] = '\0';

    node_t *node_res = NULL;

    if(strcmp(op_name, "soldate") == 0){
        node_res = GetA(str, ptr);
        if(node_res == NULL){
            return NULL;
        }
    }
    else{
        return NULL;
    }

    return node_res;
}

node_t *GetA(node_t *tokens, int *ptr){
    assert(tokens != NULL);
    assert(ptr != NULL);

    if(str[*ptr] != '('){
        return NULL;
    }
    (*ptr)++;

    node_t *node_var = GetV(str, ptr);
    if(node_var == NULL){
        return NULL;
    }

    if(str[*ptr] != ')'){
        TreeNodeDestructor(node_var);
        return NULL;
    }
    (*ptr)++;

    if(str[*ptr] != '='){
        TreeNodeDestructor(node_var);
        return NULL;
    }
    (*ptr)++;

    node_t *node_expr = GetE(str, ptr);
    if(node_expr == NULL){
        TreeNodeDestructor(node_var);
        return NULL;
    }

    node_t *node_assign = _ASSIGN(node_var, node_expr);

    return node_assign;
}

node_t *GetE(node_t *tokens, int *ptr){
    assert(tokens != NULL);
    assert(ptr != NULL);
    assert(*ptr >= 0);

    node_t *node_val1 = GetT(str, ptr);
    if(node_val1 == NULL){
        return NULL;
    }
    while(str[*ptr] == '+' || str[*ptr] == '-'){
        int op = str[*ptr];
        (*ptr)++;
        node_t *node_val2 = GetT(str, ptr);
        if(node_val2 == NULL){
            TreeNodeDestructor(node_val1);
            return NULL;
        }
        node_t *node_op = NULL;
        if(op == '+'){
            node_op = _OP(OP_ADD);                       
        }
        else{
            node_op = _OP(OP_SUB);
        }
        TreeNodeLink(node_val1, node_op, LEFT);
        TreeNodeLink(node_val2, node_op, RIGHT);
        node_val1 = node_op;
    } 
    return node_val1;
}

node_t *GetT(node_t *tokens, int *ptr){
    assert(tokens != NULL);
    assert(ptr != NULL);
    assert(*ptr >= 0);

    node_t *node_val1 = GetPOW(str, ptr);
    if(node_val1 == NULL){
        return NULL;
    }
    while(str[*ptr] == '*' || str[*ptr] == '/'){
        int op = str[*ptr];
        (*ptr)++;
        node_t *node_val2 = GetPOW(str, ptr);
        if(node_val2 == NULL){
            TreeNodeDestructor(node_val1);
            return NULL;
        }
        node_t *node_op = NULL;
        if(op == '*'){
            node_op = _OP(OP_MUL); 
        }
        else{
            node_op = _OP(OP_DIV);
        }
        TreeNodeLink(node_val1, node_op, LEFT);
        TreeNodeLink(node_val2, node_op, RIGHT);
        node_val1 = node_op;
    } 
    return node_val1;
}

node_t *GetPOW(node_t *tokens, int *ptr){
    assert(tokens != NULL);
    assert(ptr != NULL);
    assert(*ptr >= 0);

    node_t *node_val1 = GetP(str, ptr);
    if(node_val1 == NULL){
        return NULL;
    }
    if(str[*ptr] == '^'){
        (*ptr)++;
        node_t *node_val2 = GetP(str, ptr);
        if(node_val2 == NULL){
            TreeNodeDestructor(node_val1);
            return NULL;
        }
        node_t *node_op = _OP(OP_POW);
        TreeNodeLink(node_val1, node_op, LEFT);
        TreeNodeLink(node_val2, node_op, RIGHT);
        node_val1 = node_op;
    }
    return node_val1;
}

node_t *GetP(node_t *tokens, int *ptr){
    assert(tokens != NULL);
    assert(ptr != NULL);
    assert(*ptr >= 0);

    if(str[*ptr] == '('){
        (*ptr)++;
        node_t *node_val = GetE(str, ptr);
        if(str[*ptr] != ')'){
            return NULL;
        }
        (*ptr)++;
        return node_val;
    }
    if(('A' <= str[*ptr] && str[*ptr] <= 'Z') || ('a' <= str[*ptr] && str[*ptr] <= 'z') || str[*ptr] == '_'){
        return GetV(str, ptr);
    }
    else if('0' <= str[*ptr] && str[*ptr] <= '9'){
        return GetN(str, ptr);
    }
    else{
        return NULL;
    }
}

node_t *GetN(node_t *tokens, int *ptr){
    assert(tokens != NULL);
    assert(ptr != NULL);
    assert(*ptr >= 0);

    int val = 0;
    while('0' <= str[*ptr] && str[*ptr] <= '9'){
        val = val * 10 + (str[*ptr] - '0');
        (*ptr)++;
    }
    return _NUM(val);
}

node_t *GetV(node_t *tokens, int *ptr){
    assert(tokens != NULL);
    assert(ptr != NULL);
    assert(*ptr >= 0);

    char *var = NULL;
    int offset = 0;

    sscanf(str + *ptr, "%m[A-Za-z0-9_]%n", &var, &offset);

    *ptr += offset;

    return _VAR(var);
}

void SyntaxError(node_t *tokens, int ptr){
    assert(tokens != NULL);
    assert(ptr != NULL);

    printf("SyntaxError:\n\n");
    printf("%s\n", str);
    PPrintSpaces(ptr);
    printf("^\n");
    PPrintSpaces(ptr);
    printf("|\n");    
}

void PPrintSpaces(int number){
    assert(number >= 0);

    for(int i = 0; i < number; i++){
        printf(" ");
    }
}

#endif