











/*

GRAMMAR V7{

    G     ::= BLOCK'$'
    BLOCK ::= '{' "mach" '!' {OP} "genug" '!' '}'
    OP    ::= D|A|IF|IN|OUT|WHILE ';'

    D     ::= "soldate" V ',' "rang" E
    A     ::= "rang" V "ist" E
    IF    ::= "wenn" '(' CMP ')' ':' "befehle" BLOCK {"anders" IF} ["anders" BLOCK]
    IN    ::= '#' V
    OUT   ::= '%' E
    WHILE ::= "solange" '(' CMP ')' ':' "befehle" BLOCK

    CMP   ::= E ['<'|'>'|'!'|'=' E]
    E     ::= T{['+''-']T}
    T     ::= POW{['*''/']POW}
    POW   ::= P['^'P]
    P     ::= '('CMP')'|SQRT|V|N
    SQRT  ::= '@' P
    V     ::= [A-Za-z_]{A-Za-z_0-9}
    N     ::= {0-9}

}

*/












#ifndef PARSER_H
#define PARSER_H

#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

#include "../DSL.h"
#include "../common.cpp"
#include "../namespace.cpp"

size_t OP_SIZE = 32;

node_t *SyntaxAnalisys (node_t *tokens);

node_t *GetG    (node_t *tokens, int *ptr);
node_t *GetBLOCK(node_t *tokens, int *ptr);
node_t *GetOP   (node_t *tokens, int *ptr);
node_t *GetIN   (node_t *tokens, int *ptr);
node_t *GetOUT  (node_t *tokens, int *ptr);
node_t *GetIF   (node_t *tokens, int *ptr);
node_t *GetWHILE(node_t *tokens, int *ptr);
node_t *GetD    (node_t *tokens, int *ptr);
node_t *GetA    (node_t *tokens, int *ptr);
node_t *GetCMP  (node_t *tokens, int *ptr);
node_t *GetE    (node_t *tokens, int *ptr);
node_t *GetT    (node_t *tokens, int *ptr);
node_t *GetPOW  (node_t *tokens, int *ptr);
node_t *GetP    (node_t *tokens, int *ptr);
node_t *GetN    (node_t *tokens, int *ptr);
node_t *GetV    (node_t *tokens, int *ptr);

void SyntaxError(node_t *tokens, int ptr);

//==============================================================FUNCTIONS=======================================================

node_t *SyntaxAnalisys(node_t *tokens){
    assert(tokens != NULL);

    int ptr = 0;
    return GetG(tokens, &ptr);
}

node_t *GetG(node_t *tokens, int *ptr){
    assert(tokens != NULL);
    assert(ptr != NULL);
    assert(*ptr >= 0);

    node_t *node_block = GetBLOCK(tokens, ptr);
    if(node_block == NULL){
        SyntaxError(tokens, *ptr);
        return NULL;
    }
    if(!((ISOPERATION) && (ISHLT))){
        SyntaxError(tokens, *ptr);
        return NULL;
    }
    (*ptr)++;

    return node_block;
}

node_t *GetBLOCK(node_t *tokens, int *ptr){
    assert(tokens != NULL);
    assert(ptr != NULL);

    if(!(ISOBR)){
        return NULL;
    }
    (*ptr)++;
    if(!KEY_MACH){
        return NULL;
    }
    (*ptr)++;
    if(!ISEXC){
        return NULL;
    }
    (*ptr)++;

    node_t *node_curr = NULL;
    node_t *node_block_root   = NULL;

    while(!KEY_GENUG){ // TODO check empty node to stop loop
        node_t *node_op = GetOP(tokens, ptr);
        if(node_op == NULL){
            return NULL;
        }
        node_t *node_sys =  _SYS(SYS_NODE_OP);
        TreeNodeLink(node_op, node_sys, LEFT);
        if(node_block_root == NULL){
            node_block_root = node_sys;
            node_curr = node_block_root;
        }
        else{
            TreeNodeLink(node_sys, node_curr, RIGHT);
            node_curr = node_sys;
        }
    }

    if(!KEY_GENUG){
        TreeNodeDestructor(node_block_root);
        return NULL;
    }
    (*ptr)++;
    if(!ISEXC){
        TreeNodeDestructor(node_block_root);
        return NULL;
    }
    (*ptr)++;
    if(!(ISCBR)){
        TreeNodeDestructor(node_block_root);
        return NULL;
    }
    (*ptr)++;

    return node_block_root;
}

node_t *GetOP(node_t *tokens, int *ptr){
    assert(tokens != NULL);
    assert(ptr != NULL);
    assert(*ptr >= 0);

    node_t *node_res = NULL;

    if(KEY_WENN){
        node_res = GetIF(tokens, ptr);
    }
    else if(KEY_SOLANGE){
        node_res = GetWHILE(tokens, ptr);
    }
    else if(KEY_SOLDATE){
        node_res = GetD(tokens, ptr);
    }
    else if(KEY_RANG){
        node_res = GetA(tokens, ptr);
    }
    else if(ISIN_SYM){
        node_res = GetIN(tokens, ptr);
    }
    else if(ISOUT_SYM){
        node_res = GetOUT(tokens, ptr);
    }
    else{
        node_res = NULL;
    }
    if(!ISSEP){
        return NULL;
    }
    (*ptr)++;

    return node_res;
}

node_t *GetIN(node_t *tokens, int *ptr){
    assert(tokens != NULL);
    assert(ptr != NULL);
    assert(*ptr >= 0);

    if(!ISIN_SYM){
        return NULL;
    }
    (*ptr)++;

    node_t *node_var = GetV(tokens, ptr);
    if(node_var == NULL){
        return NULL;
    }

    node_t *node_in = _IN();
    TreeNodeLink(node_var, node_in, LEFT);

    return node_in;
}

node_t *GetOUT(node_t *tokens, int *ptr){
    assert(tokens != NULL);
    assert(ptr != NULL);
    assert(*ptr >= 0);

    if(!ISOUT_SYM){
        return NULL;
    }
    (*ptr)++;

    node_t *node_var = GetV(tokens, ptr);
    if(node_var == NULL){
        return NULL;
    }

    node_t *node_out = _OUT();
    TreeNodeLink(node_var, node_out, LEFT);

    return node_out;
}

node_t *GetIF(node_t *tokens, int *ptr){
    assert(tokens != NULL);
    assert(ptr != NULL);
    assert(*ptr >= 0);

    if(!KEY_WENN){
        return NULL;
    }
    (*ptr)++;
    if(!ISOPR){
        return NULL;
    }
    (*ptr)++;

    node_t *node_if = _IF();

    node_t *node_cond = GetCMP(tokens, ptr);
    if(node_cond == NULL){
        return NULL;
    }

    TreeNodeLink(node_cond, node_if, LEFT);

    if(!ISCPR){
        TreeNodeDestructor(node_if);
        return NULL;
    }
    (*ptr)++;
    if(!ISCOL){
        TreeNodeDestructor(node_if);
        return NULL;
    }
    (*ptr)++;
    if(!KEY_BEFEHLE){
        TreeNodeDestructor(node_if);
        return NULL;
    }
    (*ptr)++;

    node_t *node_then = _THEN();
    TreeNodeLink(node_then, node_if, RIGHT);
    node_t *node_block_then = GetBLOCK(tokens, ptr);
    if(node_block_then == NULL){
        return NULL;
    }
    TreeNodeLink(node_block_then, node_then, LEFT);
    
    if(!KEY_ANDERS){        
        return node_if;
    }
    (*ptr)++;

    if(KEY_WENN){
        node_t *node_else_if = GetIF(tokens, ptr);
        if(node_else_if == NULL){
            TreeNodeDestructor(node_if);
            return NULL;
        }
        TreeNodeLink(node_else_if, node_then, RIGHT);
    }
    else{
        node_t *node_else = GetBLOCK(tokens, ptr);
        if(node_else == NULL){
            TreeNodeDestructor(node_if);
            return NULL;
        }
        TreeNodeLink(node_else, node_then, RIGHT);
    }

    return node_if;
}

node_t *GetWHILE(node_t *tokens, int *ptr){
    assert(tokens != NULL);
    assert(ptr != NULL);
    assert(*ptr >= 0);

    if(!KEY_SOLANGE){
        return NULL;
    }
    (*ptr)++;
    if(!ISOPR){
        return NULL;
    }
    (*ptr)++;

    node_t *node_cond = GetCMP(tokens, ptr);
    if(node_cond == NULL){
        return NULL;
    }

    if(!ISCPR){
        TreeNodeDestructor(node_cond);
        return NULL;
    }
    (*ptr)++;
    if(!ISCOL){
        TreeNodeDestructor(node_cond);
        return NULL;
    }
    (*ptr)++;
    if(!KEY_BEFEHLE){
        TreeNodeDestructor(node_cond);
        return NULL;
    }
    (*ptr)++;

    node_t *node_block = GetBLOCK(tokens, ptr);
    if(node_block == NULL){
        TreeNodeDestructor(node_cond);
        return NULL;
    }

    node_t *node_while = _WHILE();
    TreeNodeLink(node_cond,  node_while, LEFT);
    TreeNodeLink(node_block, node_while, RIGHT);

    return node_while;
}

node_t *GetD(node_t *tokens, int *ptr){
    assert(tokens != NULL);
    assert(ptr != NULL);
    assert(*ptr >= 0);

    if(!KEY_SOLDATE){
        return NULL;
    }
    (*ptr)++;

    if(!ISVAR){
        return NULL;
    }
    const char *var_name = tokens[*ptr].value.str_value;
    if(NameTableAdd(&global_nametable, var_name) == -1){
        return NULL;
    }
    node_t *node_var = _VAR(var_name);
    (*ptr)++;

    if(!ISCOM){
        return NULL;
    }
    (*ptr)++;
    if(!KEY_RANG){
        return NULL;
    }
    (*ptr)++;

    node_t *node_expr = GetE(tokens, ptr);
    if(node_expr == NULL){
        return NULL;
    }

    node_t *node_equ = _DECL();

    TreeNodeLink(node_var, node_equ, LEFT);
    TreeNodeLink(node_expr, node_equ, RIGHT);

    return node_equ;    
}

node_t *GetA(node_t *tokens, int *ptr){
    assert(tokens != NULL);
    assert(ptr != NULL);
    assert(*ptr >= 0);

    if(!KEY_RANG){
        return NULL;
    }
    (*ptr)++;

    node_t *node_var = GetV(tokens, ptr);
    if(node_var == NULL){
        return NULL;
    }

    if(!KEY_IST){
        return NULL;
    }
    (*ptr)++;

    node_t *node_expr = GetE(tokens, ptr);
    if(node_expr == NULL){
        return NULL;
    }

    node_t *node_equ = _ASSIGN();

    TreeNodeLink(node_var, node_equ, LEFT);
    TreeNodeLink(node_expr, node_equ, RIGHT);

    return node_equ;    
}

node_t *GetCMP(node_t *tokens, int *ptr){
    assert(tokens != NULL);
    assert(ptr != NULL);
    assert(*ptr >= 0);

    node_t *node_val1 = GetE(tokens, ptr);
    if(node_val1 == NULL){
        return NULL;
    }
    if(ISCMP){
        operations_t op = tokens[*ptr].value.operation_value;
        (*ptr)++;
        node_t *node_val2 = GetE(tokens, ptr);
        if(node_val2 == NULL){
            TreeNodeDestructor(node_val1);
            return NULL;
        }
        node_t *node_op = _OP(op);
        TreeNodeLink(node_val1, node_op, LEFT);
        TreeNodeLink(node_val2, node_op, RIGHT);
        node_val1 = node_op;
    }
    return node_val1;
}

node_t *GetE(node_t *tokens, int *ptr){
    assert(tokens != NULL);
    assert(ptr != NULL);
    assert(*ptr >= 0);

    node_t *node_val1 = GetT(tokens, ptr);
    if(node_val1 == NULL){
        return NULL;
    }
    while(ISADD || ISSUB){
        operations_t op = tokens[*ptr].value.operation_value;
        (*ptr)++;
        node_t *node_val2 = GetT(tokens, ptr);
        if(node_val2 == NULL){
            TreeNodeDestructor(node_val1);
            return NULL;
        }
        node_t *node_op = NULL;
        if(op == OP_ADD){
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

    node_t *node_val1 = GetPOW(tokens, ptr);
    if(node_val1 == NULL){
        return NULL;
    }
    while(ISMUL || ISDIV){
        operations_t op = tokens[*ptr].value.operation_value;
        (*ptr)++;
        node_t *node_val2 = GetPOW(tokens, ptr);
        if(node_val2 == NULL){
            TreeNodeDestructor(node_val1);
            return NULL;
        }
        node_t *node_op = NULL;
        if(op == OP_MUL){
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

    node_t *node_val1 = GetP(tokens, ptr);
    if(node_val1 == NULL){
        return NULL;
    }
    if(ISPOW){
        (*ptr)++;
        node_t *node_val2 = GetP(tokens, ptr);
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

    if(ISSQRT){
        (*ptr)++;
        node_t *node_val = GetP(tokens, ptr);
        if(node_val == NULL){
            return NULL;
        }
        node_t *node_op = _OP(OP_SQRT);
        TreeNodeLink(node_val, node_op, LEFT);
        return node_op;
    }

    if(ISOPR){
        (*ptr)++;
        node_t *node_val = GetCMP(tokens, ptr);
        if(!ISCPR){
            return NULL;
        }
        (*ptr)++;
        return node_val;
    }
    if(ISVAR){
        return GetV(tokens, ptr);
    }
    else if(ISNUM){
        return GetN(tokens, ptr);
    }
    else{
        return NULL;
    }
}

node_t *GetN(node_t *tokens, int *ptr){
    assert(tokens != NULL);
    assert(ptr != NULL);
    assert(*ptr >= 0);

    int val = tokens[*ptr].value.int_value;
    (*ptr)++;
    return _NUM(val);
}

node_t *GetV(node_t *tokens, int *ptr){
    assert(tokens != NULL);
    assert(ptr != NULL);
    assert(*ptr >= 0);

    const char *var = tokens[*ptr].value.str_value;
    if(NameTableFind(&global_nametable, var) == -1){
        printf("SemanticError, var \"%s\" is not declared!\n", var);
        return NULL;
    }
    (*ptr)++;

    return _VAR(var);
}

void SyntaxError(node_t *tokens, int ptr){
    assert(tokens != NULL);
    assert(ptr >= 0);

    printf("SystemError in token %d\n", ptr);
    PrintTokenArray(tokens, ptr);
}

#endif