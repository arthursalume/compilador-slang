#ifndef COMPILER_AST_H_
#define COMPILER_AST_H_

#include <stdio.h>
#include "compiler/token.h"

typedef enum {
    AST_PROGRAM,
    AST_FUNCTION,
    AST_PARAM,
    AST_BLOCK,
    AST_VAR_DECL,
    AST_IF,
    AST_LOOP,
    AST_RETURN,
    AST_BREAK,
    AST_CONTINUE,
    AST_ASSIGN,
    AST_EXPR_STMT,
    AST_BINARY,
    AST_UNARY,
    AST_CALL,
    AST_IDENTIFIER,
    AST_NUMBER,
    AST_STRING,
    AST_CHAR,
    AST_BOOL
} AstKind;

typedef struct AstNode AstNode;

typedef struct {
    AstNode **items;
    int count;
    int capacity;
} AstNodeArray;

struct AstNode {
    AstKind kind;
    Token token;
    Token extra;
    AstNode *first;
    AstNode *second;
    AstNode *third;
    AstNodeArray children;
};

AstNode *ast_new_node(AstKind kind);
void ast_add_child(AstNode *node, AstNode *child);
void ast_print(FILE *stream, const AstNode *node);
void ast_free(AstNode *node);

#endif
