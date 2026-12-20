#ifndef TREE_H
#define TREE_H

#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <ctype.h>
#include "strhandler.cpp"
#include "DSL.h"
#define place __FILE__, __FUNCTION__, __LINE__ 
#define TREE_DUMP(tree) TreeDump(tree, place)


static size_t global_node_counter = 0;

const char *const ERROR_COL  = "#ff0000";
const char *const SYS_COL       = "#ffffff";
const char *const KEY_COL       = "#1e00ff";
const char *const OPERATOR_COL  = "#d900ff";
const char *const OPERATION_COL = "#ffd000";
const char *const VAR_COL       = "#ff00bb";
const char *const NUM_COL       = "#00ff4c";
const char *const BG_COL        = "#c0f3ff";

const char *const SEP_LINE = "____________________________________________________________________________________________________________________________________________________________________________________________________________________________________________________________\n\n\n";

enum type_of_node{
    TYPE_ERROR = -1,
    NUM        =  0,
    VAR        =  1,
    OPERATION  =  2,
    OPERATOR   =  3,
    KEYWORD    =  4,
    SYSTEM     =  5
};

enum operators_t{
    OPERATOR_ERROR = -1,
    OP_IN,
    OP_OUT,
    OP_DECLARATION,
    OP_ASSIGN,
    OP_IF,
    OP_THEN,
    OP_WHILE
};

enum operations_t{
    OPERATION_ERROR = -1,
    OP_HLT = 0,
    OP_IN_SYM,
    OP_OUT_SYM,
    OP_SEP,
    OP_COM,
    OP_COL,
    OP_EQU,
    OP_EXC,
    OP_OPR,
    OP_CPR,
    OP_OBR,
    OP_CBR,
    OP_ADD,
    OP_SUB,
    OP_MUL,
    OP_DIV,
    OP_POW,
    OP_SQRT,
    OP_ABV,
    OP_BLW
};

enum keyword_t{
    keyword_error = -1,
    soldate = 0,
    rang,
    ist,
    wenn,
    befehle,
    anders,
    solange,
    mach,
    genug
};

enum system_node_t{
    SYS_NODE_ERROR = -1,
    SYS_NODE_OP    =  0,
};

enum side_t{
    ROOT = -1,
    LEFT = 0,
    RIGHT = 1
};

union elem_t{
    int int_value;
    const char *str_value;
    operations_t operation_value;
    operators_t operator_value;
    keyword_t key_value;
    system_node_t sys_value;
};

struct node_t{
    type_of_node type;
    elem_t value;
    node_t *left;
    node_t *right;
    node_t *parent;
};

struct tree_t{
    node_t *root;
};

enum tree_error_list{
    TREE_ERROR_NO_ERROR = 0,
    TREE_ERROR_F_TREE_NODE_CREATE = 1,
    TREE_ERROR_F_TREE_NODE_LINK = 2,
    TREE_ERROR_LINK_RIGHT_IS_TAKEN = 3,
    TREE_ERROR_LINK_LEFT_IS_TAKEN = 4,
    TREE_ERROR_INVALID_SIDE = 5,
    TREE_ERROR_OPEN_FILE = 6,
    TREE_ERROR_INVALID_ENTRY_IN_FILE = 7
};

node_t *TreeNewNode(type_of_node type, elem_t value, node_t *left, node_t *right);

node_t *TreeNodeCreate(type_of_node type, elem_t value);
tree_error_list TreeNodeLink(node_t *node, node_t *parent_node, side_t side);
void TreeDestructor(tree_t *tree);
void TreeNodeDestructor(node_t *node);

void TreeDump(const tree_t *tree, const char *call_file, const char *call_func, size_t call_line);
void GetTreePng(const tree_t *tree, char *png_tree_filename);
void CreateNodeDot(const node_t *node, FILE *dump_file);
void GetTreeHtml(const tree_t *tree, const char *png_tree_filename, const char *call_file, const char *call_func, size_t call_line);
void TreeHtmlCreateHeader(FILE *dump_file);

const char *GetSymOperation(operations_t op);
const char *GetSymOperator(operators_t op);
const char *GetSymSystem(system_node_t sys);
operations_t GetOperationSym(char c);
operators_t GetOperatorSym(const char *op);
system_node_t GetSystemSym(const char *sys);

node_t *TreeDeepCopy(node_t *node);
bool TreeFindVar(const node_t *node);
void TreeReplaceNodeWithChild(tree_t *tree, node_t *node, node_t *node_child);
void TreeReplaceNodeWithNum(tree_t *tree, node_t *node, int num);
bool TreeNodeComparison(node_t *node1, node_t *node2);

bool TreeSaveToFile(const tree_t *tree, const char *filename);
void SaveNodeToFile(const node_t *node, FILE *file, int depth);

void PrintSpaces(FILE *file, int number);
void SkipSpaces(const char *buffer, int *ptr);
void GetWord(const char *buffer, int *ptr, char *out, size_t max_len);
bool GetStringBetweenQuotes(const char *buffer, int *ptr, char *out, size_t max_len);

node_t *TreeNewNode(type_of_node type, elem_t value, node_t *left, node_t *right){

    node_t *node = NULL;
    switch(type){
        case NUM:
            node = TreeNodeCreate(NUM, value);
            break;
        case VAR:
            node = TreeNodeCreate(VAR, value);
            break;
        case OPERATION:
            node = TreeNodeCreate(OPERATION, value);
            break;
        case OPERATOR:
            node = TreeNodeCreate(OPERATOR, value);
            break;
        case KEYWORD:
            node = TreeNodeCreate(KEYWORD, value);
            break;
        case SYSTEM:
            node = TreeNodeCreate(SYSTEM, value);
            break;
        default:
            return NULL;
    }

    node->left = left;
    if(left != NULL){
        node->left->parent = node;
    }    

    node->right = right;
    if(right != NULL){
        node->right->parent = node;
    }    

    return node;
}

node_t *TreeNodeCreate(type_of_node type, elem_t value){

    node_t *node = (node_t *)calloc(1, sizeof(node_t));
    if(node == NULL){
        fprintf(stderr, "Error in memory allocation for node\n");
        return NULL;
    }
    node->type = type;

    switch(type){
        case NUM:
            node->value.int_value = value.int_value;
            break;
        case VAR:
            node->value.str_value = value.str_value;
            break;
        case OPERATION:
            node->value.operation_value = value.operation_value;
            break;
        case OPERATOR:
            node->value.operator_value = value.operator_value;
            break;
        case KEYWORD:
            node->value.key_value = value.key_value;
            break;
        case SYSTEM:
            node->value.sys_value = value.sys_value;
            break;
        default:
            return NULL;
    }

    node->left = NULL;
    node->right = NULL;
    node->parent = NULL;

    return node;
}

tree_error_list TreeNodeLink(node_t *node, node_t *parent_node, side_t side){
    assert(node != NULL);
    assert(parent_node != NULL);

    node->parent = parent_node;

    switch(side){
        case LEFT:
            parent_node->left = node;
            break;
        case RIGHT:
            parent_node->right = node;
            break;
        default:
            fprintf(stderr, "Invalid side\n");
            return TREE_ERROR_INVALID_SIDE;
    }
    return TREE_ERROR_NO_ERROR;
}

tree_error_list TreeNodeLinkBreak(node_t *node, side_t side){
    assert(node != NULL);
    if(side == LEFT){
        node->left->parent = NULL;
        node->left = NULL;
        return TREE_ERROR_NO_ERROR;
    }
    else if(side == RIGHT){
        node->right->parent = NULL;
        node->right = NULL;
        return TREE_ERROR_NO_ERROR;
    }
    else{
        return TREE_ERROR_INVALID_SIDE;
    }

}

side_t GetSide(node_t *node){
    assert(node != NULL);

    if(node->parent->left == node){
        return LEFT;
    }
    if(node->parent->right == node){
        return RIGHT;
    }
    else{
        return ROOT;
    }
}

void TreeDestructor(tree_t *tree){
    assert(tree != NULL);

    TreeNodeDestructor(tree->root);
    tree->root = NULL;
}

void TreeNodeDestructor(node_t *node){
    assert(node != NULL);

    if(node->left != NULL){
        TreeNodeDestructor(node->left);
    }
    if(node->right != NULL){
        TreeNodeDestructor(node->right);
    }
    switch(node->type){
        case NUM:
            node->value.int_value = 0;
            break;
        case VAR:
            node->value.str_value = 0;
            break;
        case OPERATION:
            node->value.operation_value = OPERATION_ERROR;
            break;
        case OPERATOR:
            node->value.operator_value = OPERATOR_ERROR;
            break;
        case KEYWORD:
            node->value.key_value = keyword_error;
            break;
        case SYSTEM:
            node->value.sys_value = SYS_NODE_ERROR;
            break;
        default:
            assert(0);
    }
    node->left = NULL;
    node->right = NULL;
    node->parent = NULL;
    free(node);
}

node_t *TreeDeepCopy(node_t *node){
    assert(node != NULL);

    node_t *new_node = TreeNodeCreate(node->type, node->value);

    if(node->left == NULL){
        new_node->left = NULL;
    }
    else{
        node_t *left_new_node = TreeDeepCopy(node->left);
        TreeNodeLink(left_new_node, new_node, LEFT);
    }

    if(node->right == NULL){
        new_node->right = NULL;
    }
    else{
        node_t *right_new_node = TreeDeepCopy(node->right);
        TreeNodeLink(right_new_node, new_node, RIGHT);
    }
    return new_node;
}

bool TreeFindVar(const node_t *node){
    if(node == NULL){
        return false;
    }
    if(node->type == VAR || node->type == OPERATOR || node->type == SYSTEM){
        return true;
    }
    return (TreeFindVar(node->left) || TreeFindVar(node->right));
}

void TreeReplaceNodeWithChild(tree_t *tree, node_t *node, node_t *node_child){
    assert(tree != NULL);
    assert(node != NULL);
    assert(node_child != NULL);
    assert(node_child->parent == node);
    
    node_t *node_parent = node->parent;
    node_t *node_old = node;
    side_t child_side = GetSide(node_child);
    if(child_side == LEFT){
        TreeNodeDestructor(node->right);
    }
    else{
        TreeNodeDestructor(node->left);
    }

    if(node_parent == NULL){
        node = node_child;
        tree->root = node;
        node->parent = NULL;
    }
    else{
        side_t side = GetSide(node);
        node = node_child;
        TreeNodeLink(node, node_parent, side);
    }

    node_old->left = NULL;
    node_old->right = NULL;
    TreeNodeDestructor(node_old);
}

void TreeReplaceNodeWithNum(tree_t *tree, node_t *node, int num){
    assert(tree != NULL);
    assert(node != NULL);
    
    node_t *new_node = TreeNewNode(NUM, (elem_t){.int_value = num}, NULL, NULL);
    node_t *parent_node = node->parent;
    if(parent_node == NULL){
        tree->root = new_node;
        new_node->parent = NULL;
    }
    else{
        side_t side = GetSide(node);
        TreeNodeLink(new_node, parent_node, side);
    }
    TreeNodeDestructor(node);
}

operations_t GetOperationSym(char c){
    switch(c){
        case '$':    return OP_HLT;
        case '#':    return OP_IN_SYM;
        case '%':    return OP_OUT_SYM;
        case '@':    return OP_SQRT;
        case ';':    return OP_SEP;
        case ',':    return OP_COM;
        case ':':    return OP_COL;
        case '!':    return OP_EXC;
        case '=':    return OP_EQU;
        case '{':    return OP_OBR;    
        case '}':    return OP_CBR;
        case '(':    return OP_OPR;
        case ')':    return OP_CPR;
        case '+':    return OP_ADD;
        case '-':    return OP_SUB;
        case '*':    return OP_MUL;
        case '/':    return OP_DIV;
        case '^':    return OP_POW;
        case '<':    return OP_BLW;
        case '>':    return OP_ABV;
        default:     return OPERATION_ERROR;
    }
}
const char *GetSymOperation(operations_t op){
    switch(op){
        case OP_HLT:      return "$";
        case OP_IN_SYM:   return "#";
        case OP_OUT_SYM:  return "%";
        case OP_SQRT:      return "@";
        case OP_SEP:      return ";";
        case OP_COM:      return ",";
        case OP_COL:      return ":";
        case OP_EXC:      return "!";
        case OP_EQU:      return "=";
        case OP_OPR:      return "(";
        case OP_CPR:      return ")";
        case OP_OBR:      return "{";
        case OP_CBR:      return "}";
        case OP_ADD:      return "+";
        case OP_SUB:      return "-";
        case OP_MUL:      return "*";
        case OP_DIV:      return "/";
        case OP_POW:      return "^";
        case OP_BLW:      return "<";
        case OP_ABV:      return ">";
        default:          return NULL;
    }
}

operators_t GetOperatorSym(const char *op){
    assert(op != NULL);
    
    if(strcmp(op, "soldate") == 0){
        return OP_DECLARATION;
    }
    else if(strcmp(op, "ist") == 0){
        return OP_ASSIGN;
    }
    else if(strcmp(op, "wenn") == 0){
        return OP_IF;
    }
    else if(strcmp(op, "befehle") == 0){
        return OP_THEN;
    }
    else if(strcmp(op, "#") == 0){
        return OP_IN;
    }
    else if(strcmp(op, "%") == 0){
        return OP_OUT;
    }
    else if(strcmp(op, "solange") == 0){
        return OP_WHILE;
    }
    else{
        return OPERATOR_ERROR;
    }
}

const char *GetSymOperator(operators_t op){
    switch(op){
        case OP_IN:
            return "#";
        case OP_OUT:
            return "%";
        case OP_SQRT:
            return "@";
        case OP_ASSIGN:
            return "ist";
        case OP_DECLARATION:
            return "soldate";
        case OP_IF:
            return "wenn";
        case OP_THEN:
            return "befehle";
        case OP_WHILE:
            return "solange";
        default:
            return "$";
    }
}

const char *GetSymSystem(system_node_t sys){
    switch(sys){
        case SYS_NODE_OP:
            return "OP";
        default:
            return NULL;
    }
}

system_node_t GetSystemSym(const char *sys){
    assert(sys != NULL);

    if(strcmp(sys, "OP") == 0){
        return SYS_NODE_OP;
    }
    else{
        return SYS_NODE_ERROR;
    }
}

keyword_t GetKeyword(const char *keyword_name){
    assert(keyword_name != NULL);

    if(strcmp(keyword_name, "soldate") == 0){
        return soldate;
    }
    else if(strcmp(keyword_name, "rang") == 0){
        return rang;
    }
    else if(strcmp(keyword_name, "ist") == 0){
        return ist;
    }
    else if(strcmp(keyword_name, "wenn") == 0){
        return wenn;
    }
    else if(strcmp(keyword_name, "befehle") == 0){
        return befehle;
    }
    else if(strcmp(keyword_name, "anders") == 0){
        return anders;
    }
    else if(strcmp(keyword_name, "solange") == 0){
        return solange;
    }
    else if(strcmp(keyword_name, "mach") == 0){
        return mach;
    }
    else if(strcmp(keyword_name, "genug") == 0){
        return genug;
    }
    else{
        return keyword_error;
    }
}

const char *GetSymKeyword(keyword_t key){
    switch(key){
        case soldate:
            return "soldate";
        case rang:
            return "rang";
        case ist:
            return "ist";
        case wenn:
            return "wenn";
        case befehle:
            return "befehle";
        case anders:
            return "anders";
        case solange:
            return "solange";
        case mach:
            return "mach";
        case genug:
            return "genug";
        default: return NULL;
    }
}

bool TreeNodeComparison(node_t *node1, node_t *node2){
    
    if(node1 == NULL && node2 == NULL){
        return true;
    }
    if(node1 == NULL || node2 == NULL){
        return false;
    }
    if(node1->type != node2->type){
        return false;
    }
    switch(node1->type){
        case NUM:
            if(node1->value.int_value != node2->value.int_value) return false;
            break;
        case VAR:
            if(strcmp(node1->value.str_value, node2->value.str_value) != 0) return false;
            break;
        case OPERATION:
            if(node1->value.operation_value != node2->value.operation_value) return false;
            break;
        case OPERATOR:
            if(node1->value.operator_value != node2->value.operator_value) return false;
            break;
        case KEYWORD:
            if(node1->value.key_value != node2->value.key_value) return false;
            break;
        case SYSTEM:
            if(node1->value.sys_value != node2->value.sys_value) return false;
            break;
        default: break;
    }
    return TreeNodeComparison(node1->left, node2->left) && TreeNodeComparison(node1->right, node2->right);
}

//===================================================================DUMP=========================================================================

void TreeDump(const tree_t *tree, const char *call_file, const char *call_func, size_t call_line){
    assert(tree != NULL);
    assert(call_file != NULL);
    assert(call_func != NULL);

    static char png_tree_filename[64] = {};

    GetTreePng(tree, png_tree_filename);

    GetTreeHtml(tree, png_tree_filename, call_file, call_func, call_line); 
}

void GetTreePng(const tree_t *tree, char *png_tree_filename){
    assert(tree != NULL);
    assert(png_tree_filename != NULL);

    static size_t dump_counter = 0;
    dump_counter++;

    static char dot_tree_filename[128] = {};
    static char cmd[128] = {};

    sprintf(dot_tree_filename, "dots\\dump_tree_%lld.dot", dump_counter);
    sprintf(png_tree_filename, "pngs\\dump_tree_%lld.png", dump_counter);

    FILE *dump_file = fopen(dot_tree_filename, "w");
    if(dump_file == NULL){
        fprintf(stderr, "Error in dot file opening\n");
        return;
    }    

    fprintf(dump_file, "digraph G{\n");
    fprintf(dump_file, "\trankdir = TB;\n");
    fprintf(dump_file, "\tbgcolor = \"%s\";\n", BG_COL);

    CreateNodeDot(tree->root, dump_file);

    fprintf(dump_file, "}");
    fclose(dump_file);

    sprintf(cmd, "dot -Tpng %s -o %s", dot_tree_filename, png_tree_filename);
    system(cmd);
}

void CreateNodeDot(const node_t *node, FILE *dump_file){
    assert(node != NULL);
    assert(dump_file != NULL);

    const char *node_color = NULL; 

    printf("type = %d\n", node->type);
    printf("parent = [%p]\n", node->parent);

    switch(node->type){
        case NUM:
            node_color = NUM_COL;
            fprintf(dump_file, "\tnode%p[shape = circle, style = filled, fillcolor = \"%s\", label = \"%d\"];\n",
                    node, node_color, node->value.int_value);
            break;
        case VAR:
            node_color = VAR_COL;
            fprintf(dump_file, "\tnode%p[shape = circle, style = filled, fillcolor = \"%s\", label = \"%s\"];\n",
                    node, node_color, node->value.str_value);
            break;
        case OPERATION:
            node_color = OPERATION_COL;
            fprintf(dump_file, "\tnode%p[shape = circle, style = filled, fillcolor = \"%s\", label = \"%s\"];\n",
                    node, node_color, GetSymOperation(node->value.operation_value));
            break;
        case OPERATOR:
            node_color = OPERATOR_COL;
            fprintf(dump_file, "\tnode%p[shape = circle, style = filled, fillcolor = \"%s\", label = \"%s\"];\n",
                    node, node_color, GetSymOperator(node->value.operator_value));
            break;
        case KEYWORD:
            node_color = KEY_COL;
            fprintf(dump_file, "\tnode%p[shape = circle, style = filled, fillcolor = \"%s\", label = \"%s\"];\n",
                    node, node_color, GetSymKeyword(node->value.key_value));
            break;
        case SYSTEM:
            node_color = SYS_COL;
            fprintf(dump_file, "\tnode%p[shape = circle, style = filled, fillcolor = \"%s\", label = \"%s\"];\n",
                    node, node_color, GetSymSystem(node->value.sys_value));
            break;
        default:
            assert(0);
    }

    if(node->parent != NULL){
        fprintf(dump_file, "\tnode%p->node%p;\n", node->parent, node);
    }

    if(node->left != NULL){
        CreateNodeDot(node->left, dump_file);
    }
    if(node->right != NULL){
        CreateNodeDot(node->right, dump_file);
    }
}

void GetTreeHtml(const tree_t *tree, const char *png_tree_filename, const char *call_file, const char *call_func, size_t call_line){
    assert(tree != NULL);
    assert(png_tree_filename);
    assert(call_file != NULL);
    assert(call_func != NULL);

    static bool is_initialized = false;
    const char *html_filename = "dump.html";

    FILE *dump_file = fopen(html_filename, "a");
    if(dump_file == NULL){
        fprintf(stderr, "Error in html file opening\n");
        return;
    }
    if(is_initialized == false){
        TreeHtmlCreateHeader(dump_file);
        is_initialized = true;
    }

    fprintf(dump_file, "<h1>TreeDump is working...</h1>\n");
    fprintf(dump_file, "<h2>Function was called by %s at %s:%llu</h2>\n", call_file, call_func, call_line);
    
    fprintf(dump_file, "<h2>Tree:</h2>\n");
    fprintf(dump_file, "<img src=%s>\n", png_tree_filename);
    fprintf(dump_file, SEP_LINE);
    fclose(dump_file);
}

void TreeHtmlCreateHeader(FILE *dump_file){
    assert(dump_file != NULL);

    fprintf(dump_file, "<head>\n");
    fprintf(dump_file, "<title>TREE_DUMP</title>\n");
    fprintf(dump_file, "<link rel=\"icon\" href=\"favicon.ico\" sizes=\"32x32\">");
    fprintf(dump_file, "</head>\n\n");
    fprintf(dump_file, "<body style=\"background-color: %s;\">\n", BG_COL);
    fprintf(dump_file, "<pre>\n");
}

bool TreeSaveToFile(const tree_t *tree, const char *filename){
    assert(tree != NULL);
    assert(filename != NULL);

    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        printf("Error in tree save: cannot open file\n");
        return false;
    }

    SaveNodeToFile(tree->root, file, 0);
    fprintf(file, "\n");

    fclose(file);
    return true;
}

void SaveNodeToFile(const node_t *node, FILE *file, int depth){
    assert(file != NULL);

    if(node == NULL){
        fprintf(file, "()");
        return;
    }

    fprintf(file, "\n");
    PrintSpaces(file, depth * 4);
    fprintf(file, "( ");

    switch(node->type){
        case NUM:
            fprintf(file, "NUM %d ", node->value.int_value);
            break;
        case VAR:
            fprintf(file, "VAR \"%s\" ", node->value.str_value);
            break;
        case OPERATION:
            fprintf(file, "OPERATION \"%s\" ", GetSymOperation(node->value.operation_value));
            break;
        case OPERATOR:
            fprintf(file, "OPERATOR \"%s\" ", GetSymOperator(node->value.operator_value));
            break;
        case KEYWORD:
            fprintf(file, "KEYWORD \"%s\" ", GetSymKeyword(node->value.key_value));
            break;
        case SYSTEM:
            fprintf(file, "SYSTEM \"%s\" ", GetSymSystem(node->value.sys_value));
            break;
        default:
            printf("Tree save error invalid node type\n");
            return;
    }

    SaveNodeToFile(node->left, file, depth + 1);
    fprintf(file, " ");
    SaveNodeToFile(node->right, file, depth + 1);

    fprintf(file, " )");
}

node_t *LoadNodeFromBuffer(const char *buffer, int *ptr){
    assert(buffer != NULL);
    assert(ptr != NULL);

    SkipSpaces(buffer, ptr);

    if(buffer[*ptr] != '('){
        printf("Error in tree loading: there isn't any \"(\"");
        return NULL;
    }
    (*ptr)++;

    SkipSpaces(buffer, ptr);
    if(buffer[*ptr] == ')'){
        (*ptr)++;
        return NULL;
    }

    char str[128] = {};
    GetWord(buffer, ptr, str, sizeof(str));

    node_t *node = NULL;

    if(strcmp(str, "NUM") == 0){
        SkipSpaces(buffer, ptr);
        int val = 0;
        int offset = 0;
        if (sscanf(buffer + *ptr, "%d%n", &val, &offset) != 1){
            return NULL;
        }
        *ptr += offset;
        node = _NUM(val);
    }
    else{
        char val_str[128] = {};
        if (GetStringBetweenQuotes(buffer, ptr, val_str, sizeof(val_str)) == 0){
            return NULL;
        }

        if(strcmp(str, "VAR") == 0){
            node = _VAR(strdup(val_str));
        }
        else if(strcmp(str, "OPERATION") == 0){
            node = _OP(GetOperationSym(*val_str));
        }
        else if(strcmp(str, "OPERATOR") == 0){
            node = TreeNewNode(OPERATOR, (elem_t){.operator_value = GetOperatorSym(val_str)}, NULL, NULL);
        }
        else if(strcmp(str, "KEYWORD") == 0){
            node = TreeNewNode(KEYWORD, (elem_t){.key_value = GetKeyword(val_str)}, NULL, NULL);
        }
        else if(strcmp(str, "SYSTEM") == 0){
            node = _SYS(GetSystemSym(val_str));
        }
        else {
            fprintf(stderr, "TreeLoadError: unknown node type '%s'\n", str);
            return NULL;
        }
    }

    node_t *left  = LoadNodeFromBuffer(buffer, ptr);
    node_t *right = LoadNodeFromBuffer(buffer, ptr);

    if (left != NULL)  TreeNodeLink(left, node, LEFT);
    if (right != NULL) TreeNodeLink(right, node, RIGHT);

    SkipSpaces(buffer, ptr);
    if (buffer[*ptr] != ')') {
        fprintf(stderr, "TreeLoadError: expected ')' at ptr %zu\n", *ptr);
        TreeNodeDestructor(node);
        return NULL;
    }
    (*ptr)++;

    return node;
}

void SkipSpaces(const char *buffer, int *ptr){
    while ((buffer[*ptr] != '\0') && (isspace(buffer[*ptr]))){
        (*ptr)++;
    }
}

void GetWord(const char *buffer, int *ptr, char *out, size_t max_len){
    SkipSpaces(buffer, ptr);

    size_t i = 0;
    while((buffer[*ptr] != '\0') && (!isspace(buffer[*ptr])) &&
          (buffer[*ptr] != '(') && (buffer[*ptr] != ')') && (i < (max_len - 1))){
        out[i] = buffer[(*ptr)];
        i++;
        (*ptr)++;
    }
    out[i] = '\0';
}

bool GetStringBetweenQuotes(const char *buffer, int *ptr, char *out, size_t max_len){
    assert(buffer != NULL);
    assert(ptr != NULL);

    SkipSpaces(buffer, ptr);
    if(buffer[*ptr] != '"'){
        return false;
    }
    (*ptr)++;

    int i = 0;
    while((buffer[*ptr] != '\0') && (buffer[*ptr] != '"') && (i < (max_len - 1))){
        out[i] = buffer[(*ptr)];
        i++;
        (*ptr)++;
    }
    out[i] = '\0';

    if(buffer[*ptr] != '"'){
        return false;
    }
    (*ptr)++;
    return true;
}

void PrintSpaces(FILE *file, int number){
    assert(file != NULL);
    assert(number >= 0);

    for(int i = 0; i < number; i++){
        fprintf(file, " ");
    }
}
#endif