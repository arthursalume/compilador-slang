#ifndef COMPILER_TOKEN_H_
#define COMPILER_TOKEN_H_

#define TOKEN_LIST \
    X(TOK_LPAREN)        /* ( */ \
    X(TOK_RPAREN)        /* ) */ \
    X(TOK_LBRACE)        /* { */ \
    X(TOK_RBRACE)        /* } */ \
    X(TOK_COLON)         /* : */ \
    X(TOK_SEMICOLON)     /* ; */ \
    X(TOK_COMMA)         /* , */ \
    X(TOK_PLUS)          /* + */ \
    X(TOK_MINUS)         /* - */ \
    X(TOK_STAR)          /* * */ \
    X(TOK_SLASH)         /* / */ \
    X(TOK_ASSIGN)        /* = */ \
    X(TOK_EQ)            /* == */ \
    X(TOK_BANG_EQ)       /* != */ \
    X(TOK_GT)            /* > */ \
    X(TOK_LT)            /* < */ \
    X(TOK_GT_EQ)         /* >= */ \
    X(TOK_LT_EQ)         /* <= */ \
    X(TOK_ARROW)         /* -> */ \
    X(TOK_AND)           /* && or and */ \
    X(TOK_OR)            /* || or or */ \
    X(TOK_NOT)           /* !  or not */ \
    X(TOK_CHAR)          /* Ex: 'c' */ \
    X(TOK_NUMBER)        /* number literal */ \
    X(TOK_STRING)        /* string literal */ \
    X(TOK_IDENTIFIER)    /* identifier */ \
    X(TOK_KW_INT)        /* int */ \
    X(TOK_KW_FLOAT)      /* float */ \
    X(TOK_KW_VOID)       /* void */ \
    X(TOK_KW_BOOL)       /* bool */ \
    X(TOK_KW_CHAR)       /* char */ \
    X(TOK_KW_STRING)     /* string */ \
    X(TOK_KW_IF)         /* if */ \
    X(TOK_KW_ELSE)       /* else */ \
    X(TOK_KW_LOOP)       /* loop */ \
    X(TOK_KW_BREAK)      /* break */ \
    X(TOK_KW_CONTINUE)   /* continue */ \
    X(TOK_KW_RETURN)     /* return */ \
    X(TOK_KW_FN)         /* fn */ \
    X(TOK_KW_TRUE)       /* true */ \
    X(TOK_KW_FALSE)      /* false */ \
    X(TOK_ERROR)         /* <error> */ \
    X(TOK_EOF)           /* <eof> */ \
    X(TOK_PERCENT)


// Passo 1: Definir o Enum
typedef enum {
#define X(name) name,
    TOKEN_LIST
#undef X
} TokenType;

// Passo 2: Definir o Array de Strings (para debug)
static const char* const TokenNames[] = {
#define X(name) #name,
    TOKEN_LIST
#undef X
};

// Estrutura do Token
// Note o uso de 'String View' (ponteiro + tamanho) para evitar alocações.
typedef struct {
    TokenType type;
    const char *start; // Aponta para o início do lexema no código fonte
    int length;        // Tamanho do lexema
    int line;          // Para mensagens de erro
} Token;

void token_print(Token *token);
void token_println(Token *token);

#endif
