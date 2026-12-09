#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include "compiler/ast.h"

static void ast_print_tree(FILE *stream, const AstNode *node, const char *prefix, bool is_last);

static void *xrealloc(void *pointer, size_t size) {
    void *result = realloc(pointer, size);
    if (result == NULL) {
        fprintf(stderr, "Erro: memória insuficiente.\n");
        exit(74);
    }
    return result;
}

AstNode *ast_new_node(AstKind kind) {
    AstNode *node = (AstNode *)calloc(1, sizeof(AstNode));
    if (node == NULL) {
        fprintf(stderr, "Erro: memória insuficiente.\n");
        exit(74);
    }

    node->kind = kind;
    return node;
}

void ast_add_child(AstNode *node, AstNode *child) {
    if (node->children.count == node->children.capacity) {
        int old_capacity = node->children.capacity;
        int new_capacity = old_capacity < 8 ? 8 : old_capacity * 2;
        node->children.items = (AstNode **)xrealloc(node->children.items,
                                                    sizeof(AstNode *) * new_capacity);
        node->children.capacity = new_capacity;
    }

    node->children.items[node->children.count++] = child;
}

static void print_token(FILE *stream, Token token) {
    fprintf(stream, "%.*s", token.length, token.start);
}

static void build_child_prefix(char *buffer, size_t size, const char *prefix, bool is_last) {
    int written = snprintf(buffer, size, "%s%s", prefix, is_last ? "    " : "│   ");
    if (written < 0 || (size_t)written >= size) {
        /* Árvore profunda demais para o buffer: o prefixo é cortado, mas continua terminado em '\0'. */
        buffer[size - 1] = '\0';
    }
}

static void print_branch(FILE *stream, const char *prefix, bool is_last, const char *label) {
    fprintf(stream, "%s%s%s\n", prefix, is_last ? "└── " : "├── ", label);
}

static void print_node_label(FILE *stream, const AstNode *node) {
    switch (node->kind) {
        case AST_PROGRAM:
            fputs("Programa", stream);
            break;

        case AST_FUNCTION:
            fputs("Funcao nome=", stream);
            print_token(stream, node->token);
            fputs(" retorno=", stream);
            print_token(stream, node->extra);
            break;

        case AST_PARAM:
            fputs("Parametro nome=", stream);
            print_token(stream, node->token);
            fputs(" tipo=", stream);
            print_token(stream, node->extra);
            break;

        case AST_BLOCK:
            fputs("Bloco", stream);
            break;

        case AST_VAR_DECL:
            fputs("DeclVar nome=", stream);
            print_token(stream, node->token);
            fputs(" tipo=", stream);
            print_token(stream, node->extra);
            break;

        case AST_IF:
            fputs("Se", stream);
            break;

        case AST_LOOP:
            fputs("Laco", stream);
            break;

        case AST_RETURN:
            fputs("Retorno", stream);
            break;

        case AST_BREAK:
            fputs("Pare", stream);
            break;

        case AST_CONTINUE:
            fputs("Continua", stream);
            break;

        case AST_ASSIGN:
            fputs("Atrib nome=", stream);
            print_token(stream, node->token);
            break;

        case AST_EXPR_STMT:
            fputs("ComandoExpr", stream);
            break;

        case AST_BINARY:
            fputs("Binario op=", stream);
            print_token(stream, node->token);
            break;

        case AST_UNARY:
            fputs("Unario op=", stream);
            print_token(stream, node->token);
            break;

        case AST_CALL:
            fputs("Chamada", stream);
            break;

        case AST_IDENTIFIER:
            fputs("Identificador nome=", stream);
            print_token(stream, node->token);
            break;

        case AST_NUMBER:
            fputs("Numero valor=", stream);
            print_token(stream, node->token);
            break;

        case AST_STRING:
            fputs("Texto valor=", stream);
            print_token(stream, node->token);
            break;

        case AST_CHAR:
            fputs("Caractere valor=", stream);
            print_token(stream, node->token);
            break;

        case AST_BOOL:
            fputs("Booleano valor=", stream);
            fputs(node->token.type == TOK_KW_TRUE ? "true" : "false", stream);
            break;
    }
}

static void print_labeled_child(FILE *stream,
                                const char *prefix,
                                bool is_last,
                                const char *label,
                                const AstNode *child) {
    char child_prefix[1024];

    print_branch(stream, prefix, is_last, label);
    build_child_prefix(child_prefix, sizeof(child_prefix), prefix, is_last);
    ast_print_tree(stream, child, child_prefix, true);
}

static void ast_print_tree(FILE *stream, const AstNode *node, const char *prefix, bool is_last) {
    char child_prefix[1024];

    if (node == NULL) {
        return;
    }

    fprintf(stream, "%s%s", prefix, is_last ? "└── " : "├── ");
    print_node_label(stream, node);
    fputc('\n', stream);

    build_child_prefix(child_prefix, sizeof(child_prefix), prefix, is_last);

    switch (node->kind) {
        case AST_PROGRAM:
            for (int i = 0; i < node->children.count; i++) {
                ast_print_tree(stream,
                               node->children.items[i],
                               child_prefix,
                               i == node->children.count - 1);
            }
            break;

        case AST_FUNCTION:
            for (int i = 0; i < node->children.count; i++) {
                ast_print_tree(stream,
                               node->children.items[i],
                               child_prefix,
                               i == node->children.count - 1 && node->first == NULL);
            }
            if (node->first != NULL) {
                ast_print_tree(stream, node->first, child_prefix, true);
            }
            break;

        case AST_BLOCK:
            for (int i = 0; i < node->children.count; i++) {
                ast_print_tree(stream,
                               node->children.items[i],
                               child_prefix,
                               i == node->children.count - 1);
            }
            break;

        case AST_VAR_DECL:
        case AST_RETURN:
        case AST_ASSIGN:
        case AST_EXPR_STMT:
        case AST_UNARY:
            if (node->first != NULL) {
                ast_print_tree(stream, node->first, child_prefix, true);
            }
            break;

        case AST_IF:
            print_labeled_child(stream, child_prefix, node->third == NULL && node->second == NULL, "Condicao", node->first);
            print_labeled_child(stream, child_prefix, node->third == NULL, "Entao", node->second);
            if (node->third != NULL) {
                print_labeled_child(stream, child_prefix, true, "Senao", node->third);
            }
            break;

        case AST_LOOP:
            if (node->first != NULL) {
                print_labeled_child(stream, child_prefix, node->second == NULL, "Condicao", node->first);
            }
            if (node->second != NULL) {
                ast_print_tree(stream, node->second, child_prefix, true);
            }
            break;

        case AST_BINARY:
            if (node->first != NULL) {
                ast_print_tree(stream, node->first, child_prefix, false);
            }
            if (node->second != NULL) {
                ast_print_tree(stream, node->second, child_prefix, true);
            }
            break;

        case AST_CALL:
            print_labeled_child(stream,
                                child_prefix,
                                node->children.count == 0,
                                "Alvo",
                                node->first);
            for (int i = 0; i < node->children.count; i++) {
                print_labeled_child(stream,
                                    child_prefix,
                                    i == node->children.count - 1,
                                    "Argumento",
                                    node->children.items[i]);
            }
            break;

        case AST_PARAM:
        case AST_BREAK:
        case AST_CONTINUE:
        case AST_IDENTIFIER:
        case AST_NUMBER:
        case AST_STRING:
        case AST_CHAR:
        case AST_BOOL:
            break;
    }
}

void ast_print(FILE *stream, const AstNode *node) {
    if (node == NULL) {
        return;
    }

    print_node_label(stream, node);
    fputc('\n', stream);

    for (int i = 0; i < node->children.count; i++) {
        ast_print_tree(stream, node->children.items[i], "", i == node->children.count - 1);
    }
}

void ast_free(AstNode *node) {
    if (node == NULL) {
        return;
    }

    ast_free(node->first);
    ast_free(node->second);
    ast_free(node->third);

    for (int i = 0; i < node->children.count; i++) {
        ast_free(node->children.items[i]);
    }

    free(node->children.items);
    free(node);
}
