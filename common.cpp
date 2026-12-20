#ifndef COMMON_H
#define COMMON_H




#include "tree.cpp"

void PrintTokenArray(node_t *tokens, size_t capacity){
    assert(tokens != NULL);

    for(size_t i = 0; i < capacity; i++){
        switch(tokens[i].type){
            case NUM:
                printf("i = %llu; type = NUM, value = [%d]\n", i, tokens[i].value.int_value);
                break;
            case VAR:
                printf("i = %llu; type = VAR, value = [%s]\n", i, tokens[i].value.str_value);
                break;
            case OPERATION:
                printf("i = %llu; type = OPERATION, value = [%s]\n", i, GetSymOperation(tokens[i].value.operation_value));
                break;
            case KEYWORD:
                printf("i = %llu; type = KEYWORD, value = [%s]\n", i, GetSymKeyword(tokens[i].value.key_value));
                break;
            case SYSTEM:
                printf("i = %llu; type = SYSTEM, value = [%s]\n", i, GetSymSystem(tokens[i].value.sys_value));
                break;
            default: assert(0);
            
        }
    }
}

#endif