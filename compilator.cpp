#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

#include "tree.cpp"
#include "DSL.h"

node_t *StringParsing(const char *str);

node_t *GetG4(const char *str);
node_t *GetE(const char *str, int *ptr);
node_t *GetT(const char *str, int *ptr);
node_t *GetP(const char *str, int *ptr);
node_t *GetN(const char *str, int *ptr);
void SyntaxError();

int main(){

    tree_t tree = {};

    const char *str = "10*2+5*(20*4+100)+1$";
    tree.root = StringParsing(str);

    TREE_DUMP(&tree);

    return 0;
}

node_t *StringParsing(const char *str){
    assert(str != NULL);

    return GetG4(str);
}

node_t *GetG4(const char *str){
    assert(str != NULL);

    int ptr = 0;
    node_t *node_val = GetE(str, &ptr);
    if(str[ptr] != '$'){
        printf("%c\n", str[ptr]);
        SyntaxError();
    }
    ptr++;
    
    return node_val;
}

node_t *GetE(const char *str, int *ptr){
    assert(str != NULL);
    assert(ptr != NULL);
    assert(*ptr >= 0);

    node_t *node_val1 = GetT(str, ptr);
    while(str[*ptr] == '+' || str[*ptr] == '-'){
        int op = str[*ptr];
        (*ptr)++;
        node_t *node_val2 = GetT(str, ptr);
        node_t *node_op = NULL; 
        if(op == '+'){
            node_op = OP(ADD);                       
        }
        else{
            node_op = OP(SUB);
        }
        TreeNodeLink(node_val1, node_op, LEFT);
        TreeNodeLink(node_val2, node_op, RIGHT);
        node_val1 = node_op;
    } 
    return node_val1;
}

node_t *GetT(const char *str, int *ptr){
    assert(str != NULL);
    assert(ptr != NULL);
    assert(*ptr >= 0);

    node_t *node_val1 = GetP(str, ptr);
    while(str[*ptr] == '*' || str[*ptr] == '/'){
        int op = str[*ptr];
        (*ptr)++;
        node_t *node_val2 = GetP(str, ptr);
        node_t *node_op = NULL;
        if(op == '*'){
            node_op = OP(MUL); 
        }
        else{
            node_op = OP(DIV);
        }
        TreeNodeLink(node_val1, node_op, LEFT);
        TreeNodeLink(node_val2, node_op, RIGHT);
        node_val1 = node_op;
    } 
    return node_val1;
}

node_t *GetP(const char *str, int *ptr){
    assert(str != NULL);
    assert(ptr != NULL);
    assert(*ptr >= 0);

    if(str[*ptr] == '('){
        (*ptr)++;
        node_t *node_val = GetE(str, ptr);
        if(str[*ptr] != ')'){
            SyntaxError();
        }
        (*ptr)++;
        return node_val;
    }
    else{
        return GetN(str, ptr);
    }
}

node_t *GetN(const char *str, int *ptr){
    assert(str != NULL);
    assert(ptr != NULL);
    assert(*ptr >= 0);

    int val = 0;
    while('0' <= str[*ptr] && str[*ptr] <= '9'){
        val = val * 10 + (str[*ptr] - '0');
        (*ptr)++;
    }
    return NUM(val);
}

void SyntaxError(){
    fprintf(stderr, "SyntaxError\n");
    abort();
}