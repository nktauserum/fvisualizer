#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NOB_IMPLEMENTATION
#include "nob.h"

typedef enum : uint8_t {
    Number,
    Operator
} Type;

typedef struct {
    Type type;
    union {
        int num;
        char op;
    } data;
} Token;

typedef struct {
    Token* items;
    size_t count, capacity;
} Tokens;

Tokens* tokenize(char* expression) {
    Tokens* tokens = malloc(sizeof(Tokens));
    memset(tokens, 0, sizeof(Tokens));

    int buf = 0;

    for (size_t i = 0; i < strlen(expression); ++i) {
        if (expression[i] >= '0' && expression[i] <= '9') {
            buf = buf * 10 + (expression[i] - '0');
            continue;
        }

        if (expression[i] == '+' || expression[i] == '-' || expression[i] == '/' || expression[i] == '*') {
            if (buf != 0) {
                Token num = { .type = Number, .data.num = buf };
                da_append(tokens, num);
                buf = 0;
            }

            Token op = { .type = Operator, .data.op = expression[i] };
            da_append(tokens, op);
            continue;
        }
    }

    if (buf != 0) {
        Token num = { .type = Number, .data.num = buf };
        da_append(tokens, num);
    }

    return tokens;
}

int main(void) {
    Tokens* tokens = tokenize("12+58");

    da_foreach(Token, token, tokens) {
        switch (token->type) {
        case Number:
            printf("%d\n", token->data.num);
            break;
        case Operator:
            printf("%c\n", token->data.op);
            break;
        }
    }
    
    return 0;
}
