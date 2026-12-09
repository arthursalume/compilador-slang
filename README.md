# Compilador Slang

Front-end de compilador escrito em **C17** para a linguagem **Slang**: analisador léxico, analisador sintático descendente recursivo e construção da árvore sintática abstrata (AST), com mensagens de erro que indicam a linha do problema.

![C17](https://img.shields.io/badge/C-17-A8B9CC?style=flat&logo=c&logoColor=black)
![CMake](https://img.shields.io/badge/CMake-3.20+-064F8C?style=flat&logo=cmake&logoColor=white)
![Testes](https://img.shields.io/badge/testes-25%20passando-2EA44F?style=flat)

## O que ele faz

O executável tem dois modos:

| Modo | O que mostra |
|---|---|
| `lex` | A sequência de tokens reconhecidos, com o tipo, o texto e a linha |
| `parse` | A AST do programa, desenhada como árvore |

Este programa em Slang:

```text
fn add(a: int, b: int) -> int {
    return a + b
}
```

Com `./build/compiler parse exemplo.slang`, gera:

```text
Programa
└── Funcao nome=add retorno=int
    ├── Parametro nome=a tipo=int
    ├── Parametro nome=b tipo=int
    └── Bloco
        └── Retorno
            └── Binario op=+
                ├── Identificador nome=a
                └── Identificador nome=b
```

E com `./build/compiler lex exemplo.slang`, os tokens:

```text
<TOK_KW_FN, "fn", linha=1>
<TOK_IDENTIFIER, "add", linha=1>
<TOK_LPAREN, "(", linha=1>
<TOK_IDENTIFIER, "a", linha=1>
<TOK_COLON, ":", linha=1>
<TOK_KW_INT, "int", linha=1>
...
```

Erros de sintaxe apontam a linha e o que era esperado:

```text
[linha 3] Erro perto de fim do arquivo: Esperado '}' apos o bloco.
```

## A linguagem Slang

```text
/* Comentários de bloco e // de linha */
x: int = 5
name: string = "Compiladores"
valid: bool = true

if x >= 5 and valid {
    x = x + 1
}

fn factorial(n: int) -> int {
    if n <= 1 {
        return 1
    }
    return n * factorial(n - 1)
}
```

- **Tipos:** `int`, `float`, `bool`, `char`, `string` e `void`
- **Declarações:** variáveis com tipo e valor inicial (`nome: tipo = valor`) e funções com `fn nome(params) -> tipo { ... }`
- **Controle de fluxo:** `if` / `else`, `loop { ... }` (laço infinito), `loop condicao { ... }`, `break`, `continue` e `return`
- **Operadores:** aritméticos (`+ - * / %`), comparação (`== != < <= > >=`) e lógicos nas formas simbólica e textual (`&&`/`and`, `||`/`or`, `!`/`not`)
- **Literais:** números inteiros e decimais, strings entre aspas duplas, caracteres entre aspas simples e `true`/`false`

A gramática completa está em [`tests/parser/contract.md`](tests/parser/contract.md).

## Como funciona

| Arquivo | Responsabilidade |
|---|---|
| `src/compiler/lexer.c` | Lê o código caractere a caractere e gera os tokens. Usa *lookahead* para operadores de dois caracteres (`->`, `==`, `<=`, `&&`...) e reconhece palavras reservadas com uma árvore de decisão por letra, sem tabela de hash |
| `src/compiler/parser.c` | Parser descendente recursivo: uma função por regra da gramática, com a precedência dos operadores definida pelos níveis (`or` → `and` → igualdade → comparação → soma → produto → unário → chamada) |
| `src/compiler/ast.c` | Nós da AST com filhos em vetor dinâmico, impressão da árvore e liberação da memória |
| `src/compiler/token.c` | Tipos de token e formatação para o modo `lex` |
| `src/main.c` | Lê o arquivo e escolhe o modo (`lex` ou `parse`) |

Os erros léxicos (string não terminada, número inválido, `&` ou `|` sozinhos) viram um token de erro, e os sintáticos interrompem a análise com a linha e o motivo.

## Compilando e rodando

Precisa de um compilador C (GCC ou Clang) e do CMake 3.20 ou superior. No Windows, use WSL ou MinGW.

```bash
cmake -S . -B build
cmake --build build

./build/compiler lex  tests/lexer/input/13_complete_program.slang
./build/compiler parse tests/parser/input/05_complete_program.slang
```

Códigos de saída: `0` para sucesso, `64` para uso incorreto, `65` para erro de sintaxe e `74` para falha ao ler o arquivo.

## Testes

```bash
./tests/run_tests.sh          # todos
./tests/run_tests.sh lexer    # só o léxico
./tests/run_tests.sh parser   # só o sintático
```

São **25 casos**: 16 do analisador léxico e 9 do sintático, incluindo os de erro (string não terminada, bloco sem `}`, parâmetro sem tipo...). Cada caso compara a saída do compilador com a saída esperada. Todos passam, e também rodam sem erros de memória com AddressSanitizer e UndefinedBehaviorSanitizer.

## Contexto

Trabalho da disciplina de Compiladores do curso de Ciência da Computação da FAESA (2026). A gramática da linguagem e os casos de teste foram fornecidos na disciplina; a implementação do analisador léxico, do parser e da AST está neste repositório.
