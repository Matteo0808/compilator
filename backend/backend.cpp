#include <stdio.h>
#include <assert.h>
#include "../tree.cpp"
#include "../DSL.h"
#include "../namespace.cpp"

extern nametable_t nametable;

int Backend(const char *asm_file);
int CompileNode(const node_t *node, FILE *file, int *label_counter);
int CompileIf(const node_t *node, FILE *file, int *label_counter);
int CompileWhile(const node_t *node, FILE *file, int *label_counter);
int CompileExpr(node_t *node, FILE *file);

int main(int argc, char *argv[]){
    if(argc < 2 || argc > 2){
        printf("console args error, usage: ./file.exe fileout_name.asm\n");
    }
    if(Backend(argv[1]) != NULL){
        printf("Backend error\n");
        return 1;
    }
}

int Backend(const char *asm_file){
    assert(asm_file != NULL);

    tree_t AST = {};

    int size = GetFileSize("tree_save.txt");

    char *buffer = CreateBuffer(size);
    ReadFileInBuffer("tree_save.txt", &buffer, size);

    int ptr = 0;
    AST.root = LoadNodeFromBuffer(buffer, &ptr);

    if(AST.root == NULL){
        printf("Backend error tree root = NULL\n");
        return 1;
    }

    FILE *file = fopen(asm_file, "w");
    if(file == NULL){
        printf("Backend error in asm file opening\n");
        return 1;
    }
    setbuf(file, NULL);

    int label_counter = 0;
    if(CompileNode(AST.root, file, &label_counter) != 0){
        printf("Backend error in compile node\n");
        fclose(file);
        return 1;
    }

    fprintf(file, "HLT\n");
    fclose(file);
    return 0;
}

int CompileNode(const node_t *node, FILE *file, int *label_counter){
    assert(file != NULL);

    if(node == NULL){
        return 0;
    }

    printf("node type = %d\n", node->type);
    switch(node->type){
        case SYSTEM:
            if(CompileNode(node->left, file, label_counter) != 0){
                printf("Backend error in compile node->left\n");
                return 1;
            }
            if(CompileNode(node->right, file, label_counter) != 0){
                printf("Backend error in compile node->right\n");
                return 1;
            }
            return 0;

        case OPERATOR:
            switch(node->value.operator_value){
                case OP_IN:{
                    const char *var_name = node->left->value.str_value;
                    int address = NameTableFind(&nametable, var_name);
                    if(address == -1){
                        printf("Backend error in finding var in nametable\n");
                        return 1;
                    }
                    fprintf(file, "\nIN\n");
                    fprintf(file, "POP [%d]\n\n", address);
                    return 0;
                }
                case OP_OUT:{
                    const char *var_name = node->left->value.str_value;
                    int address = NameTableFind(&nametable, var_name);
                    if(address == -1){
                        printf("Backend error in finding var in nametable\n");
                        return 1;
                    }
                    fprintf(file, "\nPUSH [%d]\n", address);
                    fprintf(file, "OUT\n\n");
                    return 0;
                }
                case OP_DECLARATION:{
                    if(CompileExpr(node->right, file) != 0){
                        printf("Backend error in compile node->right in declaration\n");
                        return 1;
                    }
                    const char *var_name = node->left->value.str_value;
                    int address = NameTableAdd(&nametable, var_name);
                    if(address == -1){
                        printf("Backend error in adding var to nametable\n");
                        return 1;
                    }
                    fprintf(file, "POP [%d]; var - [%s]\n", address, var_name);
                    return 0;
                }
                case OP_ASSIGN:{
                    if(CompileExpr(node->right, file) != 0){
                        printf("Backend error in compile node->right in assignment\n");
                        return 1;
                    }
                    const char *var_name = node->left->value.str_value;
                    int address = NameTableFind(&nametable, var_name);
                    if(address == -1){
                        printf("Backend error in finding var in nametable\n");
                        return 1;
                    }
                    fprintf(file, "POP [%d]; var - [%s]\n", address, var_name);
                    return 0;
                }
                case OP_IF:
                    return CompileIf(node, file, label_counter);
                case OP_WHILE:
                    return CompileWhile(node, file, label_counter);
                default:
                    printf("Backend error, unknown operator\n");
                    return 1;
                }
        default:        
            printf("Backend error, unknown node->type\n");
            return 1;            
    }   
}

int CompileIf(const node_t *node, FILE *file, int *label_counter){
    assert(file != NULL);
    assert(N_ISIF(node));

    int curr_label = *label_counter;
    (*label_counter)++;

    node_t *node_cond = node->left;
    node_t *node_then = node->right;

    if(N_ISCMP(node_cond)){

        if(CompileExpr(node_cond->left, file) != 0){
            return 1;
        }
        if(CompileExpr(node_cond->right, file) != 0){
            return 1;
        }

        switch(node_cond->value.operation_value){
            case OP_BLW: fprintf(file, "\nJAE :else_%d\n\n", curr_label); break;
            case OP_ABV: fprintf(file, "\nJBE :else_%d\n\n", curr_label); break;
            case OP_EQU: fprintf(file, "\nJNE :else_%d\n\n", curr_label); break;
            case OP_EXC: fprintf(file, "\nJE :else_%d\n\n",  curr_label); break;
            default:
            printf("Backend error, unknown cmp operation\n");
                return 1;
        }        
    }
    else{
        if(CompileExpr(node_cond, file) != 0){
            return 1;
        }
        fprintf(file, "PUSH 0; cmp with 0\n");
        fprintf(file, "\nJE :else_%d\n\n", curr_label);
    }

    if(CompileNode(node_then->left, file, label_counter) != 0){
        return 1;
    }
    fprintf(file, "\nJMP :endif_%d\n\n", curr_label);

    fprintf(file, ":else_%d\n", curr_label);
    if(node_then->right != NULL){
        if(CompileNode(node_then->right, file, label_counter) != 0){
            return 1;
        }
    }

    fprintf(file, "\n:endif_%d\n\n", curr_label);
    return 0;
}

int CompileWhile(const node_t *node, FILE *file, int *label_counter){
    assert(file != NULL);
    assert(N_ISWHILE(node));

    int curr_label = *label_counter;
    (*label_counter)++;

    node_t *node_cond  = node->left;
    node_t *node_block = node->right;

    fprintf(file, "\n:while_begin_%d\n\n", curr_label);

    if(N_ISCMP(node_cond)){
        if(CompileExpr(node_cond->left, file) != 0){
            return 1;
        }
        if(CompileExpr(node_cond->right, file) != 0){
            return 1;
        }

        switch(node_cond->value.operation_value){
            case OP_BLW: fprintf(file, "\nJAE :while_end_%d\n\n", curr_label); break;
            case OP_ABV: fprintf(file, "\nJBE :while_end_%d\n\n", curr_label); break;
            case OP_EQU: fprintf(file, "\nJNE :while_end_%d\n\n", curr_label); break;
            case OP_EXC: fprintf(file, "\nJE :while_end_%d\n\n",  curr_label); break;
            default:
                printf("Backend error, unknown cmp operation in while\n");
                return 1;
        }
    }
    else{
        if(CompileExpr(node_cond, file) != 0){
            return 1;
        }
        fprintf(file, "\nPUSH 0\n");
        fprintf(file, "JE :while_end_%d\n\n", curr_label);
    }

    if(CompileNode(node_block, file, label_counter) != 0){
        return 1;
    }

    fprintf(file, "\nJMP :while_begin_%d\n", curr_label);
    fprintf(file, ":while_end_%d\n\n", curr_label);

    return 0;
}

int CompileExpr(node_t *node, FILE *file){
    assert(node != NULL);
    assert(file != NULL);

     switch(node->type){
        case NUM:
            fprintf(file, "PUSH %d\n", node->value.int_value);
            return 0;

        case VAR:{
            int address = NameTableFind(&nametable, node->value.str_value);
            if(address == -1){
                printf("BackendError: unknown variable \"%s\"\n", node->value.str_value);
                return 1;
            }
            fprintf(file, "PUSH [%d]; var - [%s]\n", address, node->value.str_value);
            return 0;
        }

        case OPERATION:
            if(node->value.operation_value == OP_POW){
                if(node->right->type != NUM){
                    printf("BackendError: cmd POW supports only constant power value\n");
                    return 1;
                }
                if(CompileExpr(node->left, file) != 0){
                    return 1;
                }
                fprintf(file, "POW %d\n", node->right->value.int_value);
                return 0;
            }
            if(node->value.operation_value == OP_SQRT){
                if(CompileExpr(node->left, file) != 0){
                    return 1;
                }
                fprintf(file, "SQRT\n");
                return 0;
            }

            if(CompileExpr(node->left, file) != 0){
                return 1;
            }
            if(CompileExpr(node->right, file) != 0){
                return 1;
            }

            switch(node->value.operation_value){
                case OP_ADD:  fprintf(file, "ADD\n");  break;
                case OP_SUB:  fprintf(file, "SUB\n");  break;
                case OP_MUL:  fprintf(file, "MUL\n");  break;
                case OP_DIV:  fprintf(file, "DIV\n");  break;
                default:
                    printf("BackendError, unkmown operation in expression\n");
                    return 1;
            }
            return 0;

        default:
            printf("BackendError, invalid node in expression\n");
            return 1;
    }
}