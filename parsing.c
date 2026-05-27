#include <stdlib.h>
#include <stdio.h>

#include "mpc.h"

#define REPL_VERSION "0.0.1"
#define REPL_PROMPT "\x1b[1;34mλ >\x1b[0m "

#ifdef _WIN32
#include <string.h>

static char buffer[2048];

char* readline(char* prompt) {
  fputs(prompt, stdout);
  fgets(buffer, 2048, stdin);
  char* cpy = malloc(strlen(buffer)+1);
  strcpy(cpy, buffer);
  cpy[strlen(cpy)-1] = '\0';
  return cpy;
}

void add_history(char* unused) {}

#else
#include <editline/readline.h>
#endif

int main(int argc, char** argv) {
    mpc_parser_t* Number     = mpc_new("number");
    mpc_parser_t* Operator   = mpc_new("operator");
    mpc_parser_t* Expr       = mpc_new("expr");
    mpc_parser_t* Minimalisp = mpc_new("minimalisp");

    mpca_lang(MPCA_LANG_DEFAULT,
        "                                                  \
            number : /-?[0-9]+/ ;                          \
            operator : '+' | '-' | '*' | '/' ;             \
            expr : <number> | '(' <operator> <expr>+ ')' ; \
            minimalisp : /^/ <operator> <expr>+ /$/ ;      \
        ",
    Number, Operator, Expr, Minimalisp);

    printf("Welcome to the Minimalisp REPL version %s\n", REPL_VERSION);
    puts("Press Ctrl-c to exit\n");

    for (;;) {
        char* input = readline(REPL_PROMPT);
        
        add_history(input);

        mpc_result_t r;
        if (mpc_parse("<stdin>", input, Minimalisp, &r)) {
            mpc_ast_print(r.output);
            mpc_ast_delete(r.output);
        } else {
            mpc_err_print(r.error);
            mpc_err_delete(r.error);
        }

        free(input);
    }

    mpc_cleanup(4, Number, Operator, Expr, Minimalisp);

    return EXIT_SUCCESS;
}
