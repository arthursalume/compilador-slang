#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "compiler/ast.h"
#include "compiler/lexer.h"
#include "compiler/parser.h"

static char* read_file(const char* path) {
    FILE* file = fopen(path, "rb");
    if (file == NULL) {
        fprintf(stderr, "Erro: Não foi possível abrir o arquivo \"%s\".\n", path);
        exit(74);
    }

    fseek(file, 0L, SEEK_END);
    size_t fileSize = ftell(file);
    rewind(file);

    char* buffer = (char*)malloc(fileSize + 1);
    if (buffer == NULL) {
        fprintf(stderr, "Erro: Memória insuficiente para ler \"%s\".\n", path);
        exit(74);
    }

    size_t bytesRead = fread(buffer, sizeof(char), fileSize, file);
    if (bytesRead < fileSize) {
        fprintf(stderr, "Erro: Falha na leitura do arquivo \"%s\".\n", path);
        exit(74);
    }

    buffer[bytesRead] = '\0';
    fclose(file);
    return buffer;
}

static int run_lexer_mode(const char *source) {
    Lexer lexer;
    lexer_init(&lexer, source);

    Token token;
    do {
        token = lexer_next_token(&lexer);
        token_println(&token);
    } while (token.type != TOK_EOF && token.type != TOK_ERROR);

    return 0;
}

static int run_parser_mode(const char *source) {
    Parser parser;
    parser_init(&parser, source, stderr);

    AstNode *program = parser_parse(&parser);
    if (program == NULL) {
        return 65;
    }

    ast_print(stdout, program);
    ast_free(program);
    return 0;
}

int main(int argc, char* argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Uso: compiler <lex|parse> <arquivo>\n");
        return 64;
    }

    char* source = read_file(argv[2]);

    int result = 0;

    if (strcmp(argv[1], "lex") == 0) {
        result = run_lexer_mode(source);
    } else if (strcmp(argv[1], "parse") == 0) {
        result = run_parser_mode(source);
    } else {
        fprintf(stderr, "Uso: compiler <lex|parse> <arquivo>\n");
        free(source);
        return 64;
    }

    free(source);
    return result;
}
