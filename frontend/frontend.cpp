#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

#include "lexer.cpp"
#include "parser.cpp"

const size_t MIN_TOKENS_SIZE = 1024;
const size_t MAX_CODE_SIZE = 8192;

int Frontend(const char *file);
bool GetCodeBuffer(const char *input_file, char *buffer);
size_t GetTokensLen(const node_t *tokens);


int main(int argc, char *argv[]){

    if(argc < 2 || argc > 2){
        printf("console args error, usage: ./file.exe filein.heil\n");
        return 1;
    }

    if(Frontend(argv[1]) == 0){
        return 1;
    }
}

int Frontend(const char *file){

    tree_t AST = {};

    char buffer[MAX_CODE_SIZE] = {};
    if(!GetCodeBuffer(file, buffer)){
        printf("Frontend error, in getcodebuffer\n");
        return 1;
    }
    node_t *tokens = LexerCreateTokens(MIN_TOKENS_SIZE);
    if(tokens == NULL){
        printf("Frontend error, in createtokens\n");
        return 1;
    }
    LexicAnalisys(tokens, buffer);
    size_t tokens_len = GetTokensLen(tokens);
    PrintTokenArray(tokens, tokens_len);    

    AST.root = SyntaxAnalisys(tokens);
    if(AST.root == NULL){
        printf("Frontend error, ast root = NULL\n");
        return 1;        
    }

    if(TreeSaveToFile(&AST, "tree_save.txt") == false){
        printf("Frontend error, in tree save\n");
        return 1;
    }

    LexerDestroyTokens(tokens);
    TreeDestructor(&AST);

    return 0;
}

bool GetCodeBuffer(const char *input_file, char *buffer){
    assert(input_file != NULL);
    assert(buffer != NULL);

    FILE *file = fopen(input_file, "r");
    if(file == NULL){
        return false;
    }

    size_t char_read = fread(buffer, sizeof(char), MAX_CODE_SIZE - 1, file);
    if(char_read == 0){
        fclose(file);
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
    for(size_t i = 0; i < MIN_TOKENS_SIZE; i++){
        if(memcmp(&(tokens[i]), &node_empty, sizeof(node_t)) != 0){
            counter++;
        }
        else{
            break;
        }
    }
    return counter;
}