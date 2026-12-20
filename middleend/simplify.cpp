#include <math.h>
#include "../tree.cpp"
#include "../DSL.h"


double Calculate(node_t *node);
void ConstFolding(tree_t *tree, node_t *node);
void Simplify(tree_t *tree, node_t *node);
void SimplifyADD(tree_t *tree, node_t *node);
void SimplifySUB(tree_t *tree, node_t *node);
void SimplifyMUL(tree_t *tree, node_t *node);
void SimplifyDIV(tree_t *tree, node_t *node);
void SimplifyPOW(tree_t *tree, node_t *node);

double MathError(const char *call_func);

double Calculate(node_t *node){
    assert(node != NULL);

    double res = 0;

    switch(node->type){
        case NUM:
            return (double)node->value.int_value;
        case OPERATION:
            switch(node->value.operation_value){
                case OP_ADD:  res = Calculate(node->left) + Calculate(node->right); break;
                case OP_SUB:  res = Calculate(node->left) - Calculate(node->right); break;
                case OP_MUL:  res = Calculate(node->left) * Calculate(node->right); break;
                case OP_DIV:  res = Calculate(node->left) / Calculate(node->right); break;
                case OP_POW:  res = pow(Calculate(node->left), Calculate(node->right)); break;
                case OP_SQRT: res = sqrt(Calculate(node->left)); break;
                case OP_BLW:
                    if(Calculate(node->left) < Calculate(node->right)){
                        res = 1;
                    }
                    else{
                        res = 0;
                    }
                    break;
                case OP_ABV:
                    if(Calculate(node->left) > Calculate(node->right)){
                        res = 1;
                    }
                    else{
                        res = 0;
                    }
                    break;
                case OP_EQU:
                    if(Calculate(node->left) == Calculate(node->right)){
                        res = 1;
                    }
                    else{
                        res = 0;
                    }
                    break;
                case OP_EXC:
                    if(Calculate(node->left) != Calculate(node->right)){
                        res = 1;
                    }
                    else{
                        res = 0;
                    }
                    break;
                default:  return NAN;
            }
            break;
        default:
            return NAN;
    }
    if(isnan(res) == true){
        return NAN;
    }
    return res;
}

void ConstFolding(tree_t *tree, node_t *node){
    assert(tree != NULL);
    assert(node != NULL);

    if(node->type == NUM){
        return;
    }

    if(TreeFindVar(node) == false){
        node_t *new_node = _NUM((int)Calculate(node));
        if(node->parent == NULL){
            tree->root = new_node;
            new_node->parent = NULL;
        }
        else{
            side_t side = GetSide(node);
            TreeNodeLink(new_node, node->parent, side);
        }

        TreeNodeDestructor(node);
    }
    else{
        if(node->left != NULL){
            ConstFolding(tree, node->left);
        }
        if(node->right != NULL){
            ConstFolding(tree, node->right);
        }
    }
}

void Simplify(tree_t *tree, node_t *node){
    assert(tree != NULL);
    assert(node != NULL);

    if(node->type == NUM || node->type == VAR){
        return;
    }

    if(node->left != NULL){
        Simplify(tree, node->left);
    }
    if(node->right != NULL){
        Simplify(tree, node->right);
    }

    if(node->type == OPERATION){
        switch(node->value.operation_value){
            case OP_ADD:
                SimplifyADD(tree, node);
                break;
            case OP_SUB:
                SimplifySUB(tree, node);
                break;
            case OP_MUL:
                SimplifyMUL(tree, node);
                break;
            case OP_DIV:
                SimplifyDIV(tree, node);
                break;
            case OP_POW:
                SimplifyPOW(tree, node);
                break;
            default:
                break;
        }
    }
}

void SimplifyADD(tree_t *tree, node_t *node){
    assert(tree != NULL);
    assert(node != NULL);

    if(node->left->type == NUM && node->left->value.int_value == 0){
        TreeReplaceNodeWithChild(tree, node, node->right);
        return;
    } 
    else if(node->right->type == NUM && node->right->value.int_value == 0){
        TreeReplaceNodeWithChild(tree, node, node->left);
        return;
    }
}

void SimplifySUB(tree_t *tree, node_t *node){
    assert(tree != NULL);
    assert(node != NULL);

    if(node->right->type == NUM && node->right->value.int_value == 0){
        TreeReplaceNodeWithChild(tree, node, node->left);
    }
}

void SimplifyMUL(tree_t *tree, node_t *node){
    assert(tree != NULL);
    assert(node != NULL);

    if(node->left->type == NUM && node->left->value.int_value == 1){
        TreeReplaceNodeWithChild(tree, node, node->right);
        return;
    } 
    else if(node->right->type == NUM && node->right->value.int_value == 1){
        TreeReplaceNodeWithChild(tree, node, node->left);
        return;
    }
    else if((node->left->type == NUM && node->left->value.int_value == 0) ||
            (node->right->type == NUM && node->right->value.int_value == 0)){
        TreeReplaceNodeWithNum(tree, node, 0);
        return;
    }
}

void SimplifyDIV(tree_t *tree, node_t *node){
    assert(tree != NULL);
    assert(node != NULL);

    if(node->right->type == NUM && node->right->value.int_value == 0){
        MathError(__FUNCTION__);
        return;
    }
    if(node->left->type == NUM && node->left->value.int_value == 0){
        TreeReplaceNodeWithNum(tree, node, 0);
        return;
    }
    else if(node->right->type == NUM && node->right->value.int_value == 1){
        TreeReplaceNodeWithChild(tree, node, node->left);
        return;
    }
}

void SimplifyPOW(tree_t *tree, node_t *node){
    assert(tree != NULL);
    assert(node != NULL);

    if((node->left->type == NUM && node->left->value.int_value == 0) &&
        node->right->type == NUM && node->right->value.int_value == 0){
        MathError(__FUNCTION__);
        return;
    }
    if(node->left->type == NUM && node->left->value.int_value == 0){
        TreeReplaceNodeWithNum(tree, node, 0);
        return;
    }
    else if(node->right->type == NUM && node->right->value.int_value == 1){
        TreeReplaceNodeWithChild(tree, node, node->left);
        return;
    }
}

double MathError(const char *call_func){
    fprintf(stderr, "There is a math error in func %s\n", call_func);
    return NAN;
}