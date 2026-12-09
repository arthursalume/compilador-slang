#include <stdio.h>
#include "compiler/token.h"

void token_print(Token *token) {
    printf("<%s, \"%.*s\", linha=%d>",
           TokenNames[token->type],
           token->length,
           token->start,
           token->line);
}

void token_println(Token *token) {
    token_print(token);
    printf("\n");
}
