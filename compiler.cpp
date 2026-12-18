#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

#include "lexer.cpp"
#include "parser.cpp"

const size_t MIN_TOKENS_SIZE = 64;
const size_t MAX_CODE_SIZE = 1024;

bool GetCodeBuffer(const char *input_file, char *buffer);
size_t GetTokensLen(const node_t *tokens);

int main(){

    char buffer[MAX_CODE_SIZE] = {};
    if(!GetCodeBuffer("sieg.heil", buffer)){
        printf("error in getcodebuffer");
        return 1;
    }


    node_t *tokens = LexerCreateTokens(MIN_TOKENS_SIZE);

    LexicAnalisys(tokens, buffer);

    size_t tokens_len = GetTokensLen(tokens);
    printf("%llu\n", tokens_len);

    PrintTokenArray(tokens, tokens_len);

    return 0;
}

bool GetCodeBuffer(const char *input_file, char *buffer){
    assert(input_file != NULL);
    assert(buffer != NULL);

    FILE *file = fopen(input_file, "r");
    if(file == NULL){
        printf("hui1\n");
        return false;
    }

    size_t char_read = fread(buffer, sizeof(char), MAX_CODE_SIZE - 1, file);
    if(char_read == 0){
        printf("hui2\n");
        return false;
    }
    buffer[char_read] = '\0';

    fclose(file);
    return true;
}

size_t GetTokensLen(const node_t *tokens){
    assert(tokens != NULL);

    size_t counter = 0;
    node_t node_empty = {};
    for(size_t i = 0; i < MAX_CODE_SIZE; i++){
        if(memcmp(&(tokens[i]), &node_empty, sizeof(node_t)) != 0){
            counter++;
        }
        else{
            break;
        }
    }
    return counter;
}