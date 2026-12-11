#ifndef TREE_H
#define TREE_H

#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "strhandler.cpp"

#define place __FILE__, __FUNCTION__, __LINE__ 
#define TREE_DUMP(tree) TreeDump(tree, place)

static size_t global_node_counter = 0;

const char *const ERROR_COL = "#ff0000";

const char *const OP_COL =  "#ffd000";
const char *const VAR_COL = "#ff00bb";
const char *const NUM_COL = "#00ff4c";

const char *const BG_COL = "#c0f3ff";
const char *const SEP_LINE = "____________________________________________________________________________________________________________________________________________________________________________________________________________________________________________________________\n\n\n";

enum type_of_node{
    NUM = 0,
    VAR = 1,
    OP = 2
};

enum operations_t{
    OP_ERROR = -1,
    ADD = 0,
    SUB,
    MUL,
    DIV
};

enum side_t{
    ROOT = -1,
    LEFT = 0,
    RIGHT = 1
};

union elem_t{
    int int_value;
    char char_value;
    operations_t op_value;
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

tree_error_list TreeNodeAdd(tree_t *tree, node_t *parent_node, side_t side, type_of_node type, elem_t value);
node_t *TreeNodeCreate(type_of_node type, elem_t value);
tree_error_list TreeNodeLink(node_t *node, node_t *parent_node, side_t side);
void TreeDestructor(tree_t *tree);
void TreeNodeDestructor(node_t *node);

void PrintTreePre(const tree_t *tree, const char *file_name);
void PrintNodePre(const node_t *node, FILE *tree_file);
//void PrintTreeIn(const tree_t *tree, const char *file_name);
//void PrintNodeIn(const node_t *node, FILE *tree_file);
// tree_error_list TreeFileOpen(tree_t *tree, const char *file_name);
// node_t *TreeFileParsing(tree_t *tree, node_t *parent_node, side_t side, const char **str);
//void SkipSpaces(const char **str);

void TreeDump(tree_t *tree, const char *call_file, const char *call_func, size_t call_line);
void GetTreePng(tree_t *tree, char *png_tree_filename);
void CreateNodeDot(node_t *node, FILE *dump_file);
void GetTreeHtml(tree_t *tree, const char *png_tree_filename, const char *call_file, const char *call_func, size_t call_line);
void TreeHtmlCreateHeader(FILE *dump_file);

int GetCharOp(operations_t op);


tree_error_list TreeNodeAdd(tree_t *tree, node_t *parent_node, side_t side, type_of_node type, elem_t value){
    assert(tree != NULL);

    if(tree->root == NULL){
        node_t *new_node = TreeNodeCreate(type, value);
        if(new_node == NULL){
            return TREE_ERROR_F_TREE_NODE_CREATE;
        }
        tree->root = new_node;
        return TREE_ERROR_NO_ERROR;
    }

    assert(parent_node != NULL);

    node_t *new_node = TreeNodeCreate(type, value);
    if(new_node == NULL){
        return TREE_ERROR_F_TREE_NODE_CREATE;
    }
    if(TreeNodeLink(new_node, parent_node, side)){
        return TREE_ERROR_F_TREE_NODE_LINK;
    }
    return TREE_ERROR_NO_ERROR;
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
            node->value.char_value = value.char_value;
            break;
        case OP:
            node->value.op_value = value.op_value;
            break;
        default:
            assert(0);
    }

    node->left = NULL;
    node->right = NULL;
    node->parent = NULL;

    return node;
}

tree_error_list TreeNodeLink(node_t *node, node_t *parent_node, side_t side){
    assert(node != NULL);
    assert(parent_node != NULL);

    if(side == LEFT && parent_node->left != NULL){
        fprintf(stderr, "Left side is already taken\n");
        return TREE_ERROR_LINK_RIGHT_IS_TAKEN;
    }
    if(side == RIGHT && parent_node->right != NULL){
        fprintf(stderr, "Right side is already taken\n");
        return TREE_ERROR_LINK_LEFT_IS_TAKEN;
    }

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
            node->value.char_value = 0;
            break;
        case OP:
            node->value.op_value = OP_ERROR;
            break;
        default:
            assert(0);
    }
    node->left = NULL;
    node->right = NULL;
    node->parent = NULL;
    free(node);
}

//===================================================================DUMP=========================================================================

void TreeDump(tree_t *tree, const char *call_file, const char *call_func, size_t call_line){
    assert(tree != NULL);
    assert(call_file != NULL);
    assert(call_func != NULL);

    static char png_tree_filename[64] = {};

    GetTreePng(tree, png_tree_filename);

    GetTreeHtml(tree, png_tree_filename, call_file, call_func, call_line); 
}

void GetTreePng(tree_t *tree, char *png_tree_filename){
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

void CreateNodeDot(node_t *node, FILE *dump_file){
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
            fprintf(dump_file, "\tnode%p[shape = circle, style = filled, fillcolor = \"%s\", label = \"%c\"];\n",
                    node, node_color, node->value.char_value);
            break;
        case OP:
            node_color = OP_COL;
            fprintf(dump_file, "\tnode%p[shape = circle, style = filled, fillcolor = \"%s\", label = \"%c\"];\n",
                    node, node_color, GetCharOp(node->value.op_value));
            break;
        default:
            assert(0);
    }
    // fprintf(dump_file, "\tnode%p[shape = Mrecord,"
    //                     "style = filled,"
    //                     "fillcolor = green,"
    //                     "label = \" {%p | {value | %s} | {left | %p} | {right | %p} | {parent | %p} }\"];\n",
    //                     node, node, node->value, node->left, node->right, node->parent);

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

void GetTreeHtml(tree_t *tree, const char *png_tree_filename, const char *call_file, const char *call_func, size_t call_line){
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

int GetCharOp(operations_t op){
    switch(op){
        case ADD: return '+';
        case SUB: return '-';
        case MUL: return '*';
        case DIV: return '/';
        default:  return '$';
    }
}

#endif