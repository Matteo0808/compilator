#ifndef DSL_H
#define DSL_H

#include "tree.cpp"


#define CC  str[ptr]  //current_char,     typeof(ptr) = int
#define CCP str[*ptr] //current_char, but typeof(ptr) = int *








#define _NUM(val)             TreeNewNode(NUM, (elem_t){.int_value = val}, NULL, NULL)
#define _VAR(var)             TreeNewNode(VAR, (elem_t){.str_value = var}, NULL, NULL)
#define _OP(op)               TreeNewNode(OPERATION , (elem_t){.operation_value = op}  , NULL, NULL)

#define _HLT(node1, node2)    TreeNewNode(OPERATION, (elem_t){.operation_value = OP_HLT}, node1, node2)
#define _SEP(node1, node2)    TreeNewNode(OPERATION, (elem_t){.operation_value = OP_SEP}, node1, node2)
#define _OBR(node1, node2)    TreeNewNode(OPERATION, (elem_t){.operation_value = OP_OBR}, node1, node2)
#define _CBR(node1, node2)    TreeNewNode(OPERATION, (elem_t){.operation_value = OP_CBR}, node1, node2)
#define _ADD(node1, node2)    TreeNewNode(OPERATION, (elem_t){.operation_value = OP_ADD}, node1, node2)
#define _SUB(node1, node2)    TreeNewNode(OPERATION, (elem_t){.operation_value = OP_SUB}, node1, node2)
#define _MUL(node1, node2)    TreeNewNode(OPERATION, (elem_t){.operation_value = OP_MUL}, node1, node2)
#define _DIV(node1, node2)    TreeNewNode(OPERATION, (elem_t){.operation_value = OP_DIV}, node1, node2)
#define _POW(node1, node2)    TreeNewNode(OPERATION, (elem_t){.operation_value = OP_POW}, node1, node2)

#define _ASSIGN(node1, node2) TreeNewNode(OPERATOR, (elem_t){.operator_value = OP_ASSIGN}, node1, node2)
#define _IF(node1, node2)     TreeNewNode(OPERATOR, (elem_t){.operator_value = OP_IF}, node1, node2)
 
#define _DL Differentiate(node->left)
#define _CL TreeDeepCopy(node->left)

#define _DR Differentiate(node->right)
#define _CR TreeDeepCopy(node->right)

#endif