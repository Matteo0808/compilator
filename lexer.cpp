#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <assert.h>
#include "tree.cpp"
#include "DSL.h"


enum char_type_t{
    CHAR_TYPE_ERROR = -1,
    CHAR_TYPE_SKIP  =  0,
    CHAR_TYPE_NUM   =  1,
    CHAR_TYPE_ALPHA =  2,
    CHAR_TYPE_OP    =  3
};

//TODO - добавить запятую - [soldate x; - обьявление(значение 0)] / [soldate x, rang 1; - инициализация единицой] 

void LexicAnalisys(node_t *tokens, const char *str);
node_t *LexerCreateTokens(size_t min_capacity);
keyword_t GetKeyword(const char *keyword_name);
void LexicalError(const char *str, int ptr);
void LPrintSpaces(int number);

void PrintTokenArray(node_t *tokens, size_t capacity);

void LexicAnalisys(node_t *tokens, const char *str){
    assert(str != NULL);

    int ptr = 0;
    int tk_ptr = 0;    

    while(CC){
        printf("*");
        char_type_t type = CHAR_TYPE_ERROR;

        if(isspace(CC)){
            type = CHAR_TYPE_SKIP;
        }
        else if(isdigit(CC)){
            type = CHAR_TYPE_NUM;
        }
        else if(CC == '+' ||
                CC == '-' ||
                CC == '*' ||
                CC == '/' ||
                CC == '^' ||
                CC == '$' ||
                CC == ';' ||
                CC == '(' ||
                CC == ')'){

            type = CHAR_TYPE_OP;
        }
        else if(isalpha(CC) || CC == '_'){
            type = CHAR_TYPE_ALPHA;
        }        

        switch(type){
            case CHAR_TYPE_SKIP:
                ptr++;
                break;
            case CHAR_TYPE_OP:
                tokens[tk_ptr].type = OPERATION;
                tokens[tk_ptr].value.operation_value = GetOperationSym(CC);
                tk_ptr++;
                ptr++;
                break;
            case CHAR_TYPE_NUM:{
                int val = 0;
                while(isdigit((CC))){
                    val = val * 10 + (CC - '0');
                    ptr++;
                }
                tokens[tk_ptr].type = NUM;
                tokens[tk_ptr].value.int_value = val;
                tk_ptr++;
                break;
            }
            case CHAR_TYPE_ALPHA:{
                char name[256] = {};

                keyword_t keyword = keyword_error;
                size_t len = 0;
                while((isalnum(CC) || CC == '_') && len < 255){
                    name[len] = CC;
                    len++;
                    ptr++; 
                }
                name[len] = '\0';
                printf("name = [%s]\n", name, CC);
                keyword = GetKeyword(name);
                if(keyword != keyword_error){
                    tokens[tk_ptr].type = KEYWORD;
                    tokens[tk_ptr].value.key_value = keyword;
                    tk_ptr++;
                    break;
                }
                else{
                    tokens[tk_ptr].type = VAR;
                    tokens[tk_ptr].value.str_value = strdup(name);
                    tk_ptr++;
                }
                break;
            } 
            default:
                LexicalError(str, ptr);
                return;
        }
    }
}

node_t *LexerCreateTokens(size_t capacity){

    node_t *node_array = (node_t *)calloc(capacity, sizeof(node_t));
    if(node_array == NULL){
        return NULL;
    }
    return node_array;
}

void LexicalError(const char *str, int ptr){
    assert(str != NULL);
    assert(ptr != NULL);

    printf("SyntaxError:\n\n");
    printf("%s\n", str);
    LPrintSpaces(ptr);
    printf("^\n");
    LPrintSpaces(ptr);
    printf("|\n");    
}

void LPrintSpaces(int number){
    assert(number >= 0);

    for(int i = 0; i < number; i++){
        printf(" ");
    }
}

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
            default: assert(0);
            
        }
    }
}