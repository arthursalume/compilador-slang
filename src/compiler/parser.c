#include <stdbool.h>
#include <stdio.h>
#include "compiler/parser.h"

static void parser_advance(Parser *parser);
static bool parser_check(Parser *parser, TokenType type);
static bool parser_check_next(Parser *parser, TokenType type);
static bool parser_match(Parser *parser, TokenType type);
static Token parser_consume(Parser *parser, TokenType type, const char *message);
static void parser_error_at(Parser *parser, Token token, const char *message);
static AstNode *parse_declaration(Parser *parser);
static AstNode *parse_function(Parser *parser);
static AstNode *parse_var_decl(Parser *parser);
static AstNode *parse_statement(Parser *parser);
static AstNode *parse_block(Parser *parser);
static AstNode *parse_if(Parser *parser);
static AstNode *parse_loop(Parser *parser);
static AstNode *parse_return(Parser *parser);
static AstNode *parse_assignment(Parser *parser);
static AstNode *parse_expression_statement(Parser *parser);
static Token parse_type(Parser *parser);
static AstNode *parse_expression(Parser *parser);
static AstNode *parse_or(Parser *parser);
static AstNode *parse_and(Parser *parser);
static AstNode *parse_equality(Parser *parser);
static AstNode *parse_comparison(Parser *parser);
static AstNode *parse_term(Parser *parser);
static AstNode *parse_factor(Parser *parser);
static AstNode *parse_unary(Parser *parser);
static AstNode *parse_call(Parser *parser);
static AstNode *parse_primary(Parser *parser);

void parser_init(Parser *parser, const char *source, FILE *error_stream) {
    lexer_init(&parser->lexer, source);
    parser->previous.type = TOK_ERROR;
    parser->previous.start = "";
    parser->previous.length = 0;
    parser->previous.line = 1;
    parser->current = lexer_next_token(&parser->lexer);
    parser->next = lexer_next_token(&parser->lexer);
    parser->had_error = false;
    parser->error_stream = error_stream;
}

static void parser_advance(Parser *parser) {
    parser->previous = parser->current;
    parser->current = parser->next;
    parser->next = lexer_next_token(&parser->lexer);
}

static bool parser_check(Parser *parser, TokenType type) {
    return parser->current.type == type;
}

static bool parser_check_next(Parser *parser, TokenType type) {
    return parser->next.type == type;
}

static bool parser_match(Parser *parser, TokenType type) {
    if (!parser_check(parser, type)) {
        return false;
    }

    parser_advance(parser);
    return true;
}

static void parser_error_at(Parser *parser, Token token, const char *message) {
    if (parser->had_error) {
        return;
    }

    parser->had_error = true;
    fprintf(parser->error_stream, "[linha %d] Erro perto de ", token.line);

    if (token.type == TOK_EOF) {
        fputs("fim do arquivo", parser->error_stream);
    } else if (token.type == TOK_ERROR) {
        fprintf(parser->error_stream, "'%.*s'", token.length, token.start);
    } else {
        fprintf(parser->error_stream, "'%.*s'", token.length, token.start);
    }

    fprintf(parser->error_stream, ": %s\n", message);
}

static Token parser_consume(Parser *parser, TokenType type, const char *message) {
    if (parser_check(parser, type)) {
        Token token = parser->current;
        parser_advance(parser);
        return token;
    }

    parser_error_at(parser, parser->current, message);
    return parser->current;
}

static Token parse_type(Parser *parser) {
    switch (parser->current.type) {
        case TOK_KW_INT:
        case TOK_KW_FLOAT:
        case TOK_KW_VOID:
        case TOK_KW_BOOL:
        case TOK_KW_CHAR:
        case TOK_KW_STRING: {
            Token type = parser->current;
            parser_advance(parser);
            return type;
        }
        default:
            parser_error_at(parser, parser->current, "Esperado um tipo.");
            return parser->current;
    }
}

AstNode *parser_parse(Parser *parser) {
    AstNode *program = ast_new_node(AST_PROGRAM);

    while (!parser_check(parser, TOK_EOF) && !parser->had_error) {
        AstNode *declaration = parse_declaration(parser);
        if (parser->had_error) {
            ast_free(declaration);
            break;
        }
        ast_add_child(program, declaration);
    }

    if (parser->had_error) {
        ast_free(program);
        return NULL;
    }

    return program;
}

static AstNode *parse_declaration(Parser *parser) {
    if (parser_match(parser, TOK_KW_FN)) {
        return parse_function(parser);
    }

    if (parser_check(parser, TOK_IDENTIFIER) && parser_check_next(parser, TOK_COLON)) {
        return parse_var_decl(parser);
    }

    return parse_statement(parser);
}

static AstNode *parse_function(Parser *parser) {
    AstNode *function = ast_new_node(AST_FUNCTION);
    function->token = parser_consume(parser, TOK_IDENTIFIER, "Esperado nome da funcao.");
    parser_consume(parser, TOK_LPAREN, "Esperado '(' apos o nome da funcao.");

    if (!parser_check(parser, TOK_RPAREN)) {
        do {
            AstNode *param = ast_new_node(AST_PARAM);
            param->token = parser_consume(parser, TOK_IDENTIFIER, "Esperado nome do parametro.");
            parser_consume(parser, TOK_COLON, "Esperado ':' apos o nome do parametro.");
            param->extra = parse_type(parser);
            ast_add_child(function, param);
        } while (parser_match(parser, TOK_COMMA));
    }

    parser_consume(parser, TOK_RPAREN, "Esperado ')' apos os parametros.");
    parser_consume(parser, TOK_ARROW, "Esperado '->' apos os parametros.");
    function->extra = parse_type(parser);
    function->first = parse_block(parser);
    return function;
}

static AstNode *parse_var_decl(Parser *parser) {
    AstNode *var_decl = ast_new_node(AST_VAR_DECL);
    var_decl->token = parser_consume(parser, TOK_IDENTIFIER, "Esperado nome da variavel.");
    parser_consume(parser, TOK_COLON, "Esperado ':' apos o nome da variavel.");
    var_decl->extra = parse_type(parser);
    parser_consume(parser, TOK_ASSIGN, "Esperado '=' apos o tipo da variavel.");
    var_decl->first = parse_expression(parser);
    return var_decl;
}

static AstNode *parse_statement(Parser *parser) {
    if (parser_check(parser, TOK_LBRACE)) {
        return parse_block(parser);
    }

    if (parser_match(parser, TOK_KW_IF)) {
        return parse_if(parser);
    }

    if (parser_match(parser, TOK_KW_LOOP)) {
        return parse_loop(parser);
    }

    if (parser_match(parser, TOK_KW_RETURN)) {
        return parse_return(parser);
    }

    if (parser_match(parser, TOK_KW_BREAK)) {
        return ast_new_node(AST_BREAK);
    }

    if (parser_match(parser, TOK_KW_CONTINUE)) {
        return ast_new_node(AST_CONTINUE);
    }

    if (parser_check(parser, TOK_IDENTIFIER) && parser_check_next(parser, TOK_ASSIGN)) {
        return parse_assignment(parser);
    }

    return parse_expression_statement(parser);
}

static AstNode *parse_block(Parser *parser) {
    AstNode *block = ast_new_node(AST_BLOCK);

    parser_consume(parser, TOK_LBRACE, "Esperado '{' antes do bloco.");

    while (!parser_check(parser, TOK_RBRACE) && !parser_check(parser, TOK_EOF) && !parser->had_error) {
        AstNode *declaration = parse_declaration(parser);
        if (parser->had_error) {
            ast_free(declaration);
            break;
        }
        ast_add_child(block, declaration);
    }

    parser_consume(parser, TOK_RBRACE, "Esperado '}' apos o bloco.");
    return block;
}

static AstNode *parse_if(Parser *parser) {
    AstNode *node = ast_new_node(AST_IF);
    node->first = parse_expression(parser);
    node->second = parse_block(parser);

    if (parser_match(parser, TOK_KW_ELSE)) {
        if (parser_match(parser, TOK_KW_IF)) {
            node->third = parse_if(parser);
        } else {
            node->third = parse_block(parser);
        }
    }

    return node;
}

static AstNode *parse_loop(Parser *parser) {
    AstNode *node = ast_new_node(AST_LOOP);

    if (parser_check(parser, TOK_LBRACE)) {
        node->second = parse_block(parser);
        return node;
    }

    node->first = parse_expression(parser);
    node->second = parse_block(parser);
    return node;
}

static AstNode *parse_return(Parser *parser) {
    AstNode *node = ast_new_node(AST_RETURN);

    if (!parser_check(parser, TOK_RBRACE) && !parser_check(parser, TOK_EOF)) {
        node->first = parse_expression(parser);
    }

    return node;
}

static AstNode *parse_assignment(Parser *parser) {
    AstNode *node = ast_new_node(AST_ASSIGN);
    node->token = parser_consume(parser, TOK_IDENTIFIER, "Esperado alvo da atribuicao.");
    parser_consume(parser, TOK_ASSIGN, "Esperado '=' apos o alvo da atribuicao.");
    node->first = parse_expression(parser);
    return node;
}

static AstNode *parse_expression_statement(Parser *parser) {
    AstNode *expr_stmt = ast_new_node(AST_EXPR_STMT);
    expr_stmt->first = parse_expression(parser);

    if (expr_stmt->first != NULL && expr_stmt->first->kind != AST_CALL) {
        parser_error_at(parser, parser->previous, "Esperado comando de chamada de funcao.");
    }

    return expr_stmt;
}

static AstNode *make_binary(Token operator, AstNode *left, AstNode *right) {
    AstNode *node = ast_new_node(AST_BINARY);
    node->token = operator;
    node->first = left;
    node->second = right;
    return node;
}

static AstNode *make_unary(Token operator, AstNode *operand) {
    AstNode *node = ast_new_node(AST_UNARY);
    node->token = operator;
    node->first = operand;
    return node;
}

static AstNode *parse_expression(Parser *parser) {
    return parse_or(parser);
}

static AstNode *parse_or(Parser *parser) {
    AstNode *expr = parse_and(parser);

    while (parser_match(parser, TOK_OR)) {
        Token operator = parser->previous;
        AstNode *right = parse_and(parser);
        expr = make_binary(operator, expr, right);
    }

    return expr;
}

static AstNode *parse_and(Parser *parser) {
    AstNode *expr = parse_equality(parser);

    while (parser_match(parser, TOK_AND)) {
        Token operator = parser->previous;
        AstNode *right = parse_equality(parser);
        expr = make_binary(operator, expr, right);
    }

    return expr;
}

static AstNode *parse_equality(Parser *parser) {
    AstNode *expr = parse_comparison(parser);

    while (parser_match(parser, TOK_EQ) || parser_match(parser, TOK_BANG_EQ)) {
        Token operator = parser->previous;
        AstNode *right = parse_comparison(parser);
        expr = make_binary(operator, expr, right);
    }

    return expr;
}

static AstNode *parse_comparison(Parser *parser) {
    AstNode *expr = parse_term(parser);

    while (parser_match(parser, TOK_GT) || parser_match(parser, TOK_GT_EQ) ||
           parser_match(parser, TOK_LT) || parser_match(parser, TOK_LT_EQ)) {
        Token operator = parser->previous;
        AstNode *right = parse_term(parser);
        expr = make_binary(operator, expr, right);
    }

    return expr;
}

static AstNode *parse_term(Parser *parser) {
    AstNode *expr = parse_factor(parser);

    while (parser_match(parser, TOK_PLUS) || parser_match(parser, TOK_MINUS)) {
        Token operator = parser->previous;
        AstNode *right = parse_factor(parser);
        expr = make_binary(operator, expr, right);
    }

    return expr;
}

static AstNode *parse_factor(Parser *parser) {
    AstNode *expr = parse_unary(parser);

    while (parser_match(parser, TOK_STAR) || parser_match(parser, TOK_SLASH) ||
           parser_match(parser, TOK_PERCENT)) {
        Token operator = parser->previous;
        AstNode *right = parse_unary(parser);
        expr = make_binary(operator, expr, right);
    }

    return expr;
}

static AstNode *parse_unary(Parser *parser) {
    if (parser_match(parser, TOK_NOT) || parser_match(parser, TOK_MINUS)) {
        Token operator = parser->previous;
        AstNode *operand = parse_unary(parser);
        return make_unary(operator, operand);
    }

    return parse_call(parser);
}

static AstNode *parse_call(Parser *parser) {
    AstNode *expr = parse_primary(parser);

    while (parser_match(parser, TOK_LPAREN)) {
        AstNode *call = ast_new_node(AST_CALL);
        call->first = expr;

        if (!parser_check(parser, TOK_RPAREN)) {
            do {
                ast_add_child(call, parse_expression(parser));
            } while (parser_match(parser, TOK_COMMA));
        }

        parser_consume(parser, TOK_RPAREN, "Esperado ')' apos os argumentos.");
        expr = call;
    }

    return expr;
}

static AstNode *parse_primary(Parser *parser) {
    AstNode *node = NULL;

    switch (parser->current.type) {
        case TOK_NUMBER:
            node = ast_new_node(AST_NUMBER);
            node->token = parser->current;
            parser_advance(parser);
            return node;

        case TOK_STRING:
            node = ast_new_node(AST_STRING);
            node->token = parser->current;
            parser_advance(parser);
            return node;

        case TOK_CHAR:
            node = ast_new_node(AST_CHAR);
            node->token = parser->current;
            parser_advance(parser);
            return node;

        case TOK_KW_TRUE:
        case TOK_KW_FALSE:
            node = ast_new_node(AST_BOOL);
            node->token = parser->current;
            parser_advance(parser);
            return node;

        case TOK_IDENTIFIER:
            node = ast_new_node(AST_IDENTIFIER);
            node->token = parser->current;
            parser_advance(parser);
            return node;

        case TOK_LPAREN: {
            parser_advance(parser);
            node = parse_expression(parser);
            parser_consume(parser, TOK_RPAREN, "Esperado ')' apos a expressao.");
            return node;
        }

        case TOK_ERROR:
            parser_error_at(parser, parser->current, parser->current.start);
            return NULL;

        default:
            parser_error_at(parser, parser->current, "Esperada uma expressao.");
            return NULL;
    }
}
