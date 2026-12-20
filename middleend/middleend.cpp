#include "../tree.cpp"
#include "../strhandler.cpp"
#include "simplify.cpp"

int Middleend();

int main(){

    if(Middleend() != 0){
        printf("Middleend error\n");
        return 1;
    }
}

int Middleend(){

    tree_t AST = {};

    int size = GetFileSize("tree_save.txt");

    char *buffer = CreateBuffer(size);
    ReadFileInBuffer("tree_save.txt", &buffer, size);

    int ptr = 0;
    AST.root = LoadNodeFromBuffer(buffer, &ptr);

    tree_t eq_tree_before = {};
    bool is_same = false;
    do{
        eq_tree_before.root = TreeDeepCopy(AST.root);
        ConstFolding(&AST, AST.root);
        Simplify(&AST, AST.root);

        is_same = TreeNodeComparison(eq_tree_before.root, AST.root);
        TreeDestructor(&eq_tree_before);
    } while(!(is_same));

    TreeSaveToFile(&AST, "tree_save.txt");

    return 0;
}