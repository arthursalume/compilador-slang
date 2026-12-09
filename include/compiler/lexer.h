#ifndef LEXER_H_
#define LEXER_H_

#include "compiler/token.h"
#include <stdbool.h>

typedef struct {
    const char *source;  // O código fonte completo
    const char *start;   // Início do token atual
    const char *current; // Cursor de leitura atual
    int line;            // Contador de linhas
} Lexer;

void lexer_init(Lexer *lexer, const char *source);
Token lexer_next_token(Lexer *lexer);

#endif
