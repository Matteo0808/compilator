#ifndef DSL_H
#define DSL_H


#define CC  str[ptr]  //current_char, typeof(ptr) = int
#define CCP str[*ptr] //current_char, typeof(ptr) = int *

#define ISNUM       (tokens[*ptr].type == NUM)
#define ISVAR       (tokens[*ptr].type == VAR)
#define ISOPERATION (tokens[*ptr].type == OPERATION)
#define ISOPERATOR  (tokens[*ptr].type == OPERATOR)
#define ISKEY       (tokens[*ptr].type == KEYWORD)

#define ISHLT       (ISOPERATION && (tokens[*ptr].value.operation_value == OP_HLT))
#define ISIN_SYM    (ISOPERATION && (tokens[*ptr].value.operation_value == OP_IN_SYM))
#define ISOUT_SYM   (ISOPERATION && (tokens[*ptr].value.operation_value == OP_OUT_SYM))
#define ISSQRT      (ISOPERATION && (tokens[*ptr].value.operation_value == OP_SQRT))
#define ISSEP       (ISOPERATION && (tokens[*ptr].value.operation_value == OP_SEP))
#define ISCOM       (ISOPERATION && (tokens[*ptr].value.operation_value == OP_COM))
#define ISCOL       (ISOPERATION && (tokens[*ptr].value.operation_value == OP_COL))
#define ISEXC       (ISOPERATION && (tokens[*ptr].value.operation_value == OP_EXC))
#define ISOBR       (ISOPERATION && (tokens[*ptr].value.operation_value == OP_OBR))
#define ISCBR       (ISOPERATION && (tokens[*ptr].value.operation_value == OP_CBR))
#define ISOPR       (ISOPERATION && (tokens[*ptr].value.operation_value == OP_OPR))
#define ISCPR       (ISOPERATION && (tokens[*ptr].value.operation_value == OP_CPR))
#define ISADD       (ISOPERATION && (tokens[*ptr].value.operation_value == OP_ADD))
#define ISSUB       (ISOPERATION && (tokens[*ptr].value.operation_value == OP_SUB))
#define ISMUL       (ISOPERATION && (tokens[*ptr].value.operation_value == OP_MUL))
#define ISDIV       (ISOPERATION && (tokens[*ptr].value.operation_value == OP_DIV))
#define ISPOW       (ISOPERATION && (tokens[*ptr].value.operation_value == OP_POW))
#define ISBLW       (ISOPERATION && (tokens[*ptr].value.operation_value == OP_BLW))
#define ISABV       (ISOPERATION && (tokens[*ptr].value.operation_value == OP_ABV))
#define ISEQU       (ISOPERATION && (tokens[*ptr].value.operation_value == OP_EQU))

#define ISCMP       (ISEXC || ISBLW || ISABV || ISEQU)

#define KEY_MACH        (ISKEY && (tokens[*ptr].value.key_value == mach))
#define KEY_GENUG       (ISKEY && (tokens[*ptr].value.key_value == genug))
#define KEY_SOLDATE     (ISKEY && (tokens[*ptr].value.key_value == soldate))
#define KEY_RANG        (ISKEY && (tokens[*ptr].value.key_value == rang))
#define KEY_IST         (ISKEY && (tokens[*ptr].value.key_value == ist))
#define KEY_WENN        (ISKEY && (tokens[*ptr].value.key_value == wenn))
#define KEY_WENN_NEXT   (ISKEY && (tokens[(*ptr) + 1].value.key_value == wenn))
#define KEY_BEFEHLE     (ISKEY && (tokens[*ptr].value.key_value == befehle))
#define KEY_ANDERS      (ISKEY && (tokens[*ptr].value.key_value == anders))
#define KEY_ANDERS_PREV (ISKEY && (tokens[(*ptr) - 1].value.key_value == anders))
#define KEY_SOLANGE     (ISKEY && (tokens[*ptr].value.key_value == solange))


#define N_ISNUM(node)       (node->type == NUM)
#define N_ISVAR(node)       (node->type == VAR)
#define N_ISOPERATION(node) (node->type == OPERATION)
#define N_ISOPERATOR(node)  (node->type == OPERATOR)
#define N_ISKEY(node)       (node->type == KEYWORD)
#define N_ISSYS(node)       (node->type == SYSTEM)

#define N_ISBLW(node)       (N_ISOPERATION(node) && ((node)->value.operation_value == OP_BLW))
#define N_ISABV(node)       (N_ISOPERATION(node) && ((node)->value.operation_value == OP_ABV))
#define N_ISEQU(node)       (N_ISOPERATION(node) && ((node)->value.operation_value == OP_EQU))
#define N_ISEXC(node)       (N_ISOPERATION(node) && ((node)->value.operation_value == OP_EXC))
#define N_ISCMP(node)       (N_ISBLW(node) || N_ISABV(node) || N_ISEQU(node) || N_ISEXC(node))
#define N_ISSQRT(node)      (N_ISOPERATION(node) && ((node)->value.operation_value == OP_SQRT))

#define N_ISIF(node)        ((N_ISOPERATOR(node)) && ((node)->value.operator_value == OP_IF))  
#define N_ISIN(node)        ((N_ISOPERATOR(node)) && ((node)->value.operator_value == OP_IN))
#define N_ISOUT(node)       ((N_ISOPERATOR(node)) && ((node)->value.operator_value == OP_OUT))
#define N_ISWHILE(node)     ((N_ISOPERATOR(node)) && ((node)->value.operator_value == OP_WHILE))


//

#define _NUM(val)             TreeNewNode(NUM, (elem_t){.int_value = val}, NULL, NULL)
#define _VAR(var)             TreeNewNode(VAR, (elem_t){.str_value = var}, NULL, NULL)
#define _OP(op)               TreeNewNode(OPERATION , (elem_t){.operation_value = op}  , NULL, NULL)
#define _OPTOR(op)            TreeNewNode(OPERATOR, (elem_t){.operator_value = op}, NULL, NULL)
#define _SYS(sys)             TreeNewNode(SYSTEM, (elem_t){.sys_value = sys}, NULL, NULL)
 
#define _HLT(node1, node2)    TreeNewNode(OPERATION, (elem_t){.operation_value = OP_HLT}, node1, node2)
#define _SEP(node1, node2)    TreeNewNode(OPERATION, (elem_t){.operation_value = OP_SEP}, node1, node2)
#define _OBR(node1, node2)    TreeNewNode(OPERATION, (elem_t){.operation_value = OP_OBR}, node1, node2)
#define _CBR(node1, node2)    TreeNewNode(OPERATION, (elem_t){.operation_value = OP_CBR}, node1, node2)
#define _ADD(node1, node2)    TreeNewNode(OPERATION, (elem_t){.operation_value = OP_ADD}, node1, node2)
#define _SUB(node1, node2)    TreeNewNode(OPERATION, (elem_t){.operation_value = OP_SUB}, node1, node2)
#define _MUL(node1, node2)    TreeNewNode(OPERATION, (elem_t){.operation_value = OP_MUL}, node1, node2)
#define _DIV(node1, node2)    TreeNewNode(OPERATION, (elem_t){.operation_value = OP_DIV}, node1, node2)
#define _POW(node1, node2)    TreeNewNode(OPERATION, (elem_t){.operation_value = OP_POW}, node1, node2)

#define _IN()     TreeNewNode(OPERATOR,  (elem_t){.operator_value = OP_IN}, NULL, NULL)
#define _OUT()    TreeNewNode(OPERATOR,  (elem_t){.operator_value = OP_OUT}, NULL, NULL)
#define _SQRT()   TreeNewNode(OPERATOR,  (elem_t){.operator_value = OP_SQRT}, NULL, NULL)
#define _DECL()   TreeNewNode(OPERATOR,  (elem_t){.operator_value = OP_DECLARATION}, NULL, NULL)
#define _ASSIGN() TreeNewNode(OPERATOR,  (elem_t){.operator_value = OP_ASSIGN}, NULL, NULL)
#define _IF()     TreeNewNode(OPERATOR,  (elem_t){.operator_value = OP_IF}, NULL, NULL)
#define _THEN()   TreeNewNode(OPERATOR,  (elem_t){.operator_value = OP_THEN}, NULL, NULL)
#define _WHILE()  TreeNewNode(OPERATOR,  (elem_t){.operator_value = OP_WHILE}, NULL, NULL)

#define _DL Differentiate(node->left)
#define _CL TreeDeepCopy(node->left)

#define _DR Differentiate(node->right)
#define _CR TreeDeepCopy(node->right)

#endif