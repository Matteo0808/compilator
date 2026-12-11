#ifndef DCL_H
#define DCL_H



#include "tree.cpp"

#define NUM(val) TreeNodeCreate(NUM, (elem_t){.int_value = val} )
#define VAR(var) TreeNodeCreate(VAR, (elem_t){.char_value = var})
#define OP(op)   TreeNodeCreate(OP , (elem_t){.op_value = op}   )



#endif