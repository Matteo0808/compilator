#include <stdio.h>
#include <stdlib.h>

const char *str = NULL;
int ptr = 0;

int GetG4(const char *s);
int GetE();
int GetT();
int GetP();
int GetN();
void SyntaxError();

int main(){

    int val = GetG4("13*(2+10)-18/3$");
    printf("val = %d", val);

    return 0;
}

int GetG4(const char *s){
    str = s;
    ptr = 0;
    int val = GetE();
    if(str[ptr] != '$'){
        printf("%c\n", str[ptr]);
        SyntaxError();
    }
    ptr++;
    return val;
}

int GetE(){
    int val1 = GetT();
    while(str[ptr] == '+' || str[ptr] == '-'){
        int op = str[ptr];
        ptr++;
        int val2 = GetT();
        if(op == '+'){
            val1 += val2; 
        }
        else{
            val1 -= val2;
        }
    } 
    return val1;
}

int GetT(){
    int val1 = GetP();
    while(str[ptr] == '*' || str[ptr] == '/'){
        int op = str[ptr];
        ptr++;
        int val2 = GetP();
        if(op == '*'){
            val1 *= val2; 
        }
        else{
            val1 /= val2;
        }
    } 
    return val1;
}

int GetP(){
    if(str[ptr] == '('){
        ptr++;
        int val = GetE();
        if(str[ptr] != ')'){
            SyntaxError();
        }
        ptr++;
        return val;
    }
    else{
        return GetN();
    }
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