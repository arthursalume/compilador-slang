#ifndef COMPILER_PARSER_H_
#define COMPILER_PARSER_H_

#include <stdbool.h>
#include <stdio.h>
#include "compiler/ast.h"
#include "compiler/lexer.h"

typedef struct {
    Lexer lexer;
    Token previous;
    Token current;
    Token next;
    bool had_error;
    FILE *error_stream;
} Parser;

void parser_init(Parser *parser, const char *source, FILE *error_stream);
AstNode *parser_parse(Parser *parser);

#endif
