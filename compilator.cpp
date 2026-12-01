#include <stdio.h>
#include <stdlib.h>

const char *str = NULL;
int ptr = 0;

int GetG1(const char *s);
int GetN();
void SyntaxError();

int main(){

    int val = GetG1("13$");
    printf("val = %d", val);

    return 0;
}

int GetG1(const char *s){
    str = s;
    ptr = 0;
    int val = GetN();
    if(s[ptr] != '$'){
        SyntaxError();
    }
    ptr++;
    return val;
}

int GetN(){
    int val = 0;
    while('0' <= str[ptr] && str[ptr] <= '9'){
        val = val * 10 + (str[ptr] - '0');
        ptr++;
    }
    return val;
}

void SyntaxError(){
    fprintf(stderr, "SyntaxError\n");
    abort();
}