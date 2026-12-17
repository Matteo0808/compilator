#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

#include "parser.cpp"

int main(){

    tree_t tree = {};

    const char *str = "soldate(x)=10;soldate(y)=20;$";
    tree.root = Parsing(str);

    TREE_DUMP(&tree);

    return 0;
}