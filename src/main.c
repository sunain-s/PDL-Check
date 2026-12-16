#include <stdio.h>
#include <stdlib.h>

#include "ast_expr.h"
#include "ast_stmt.h"

int main(void) {
    Statement *program = ast_create_sequence();

    if (program == NULL) {
        return EXIT_FAILURE;
    }

    // x = 10;
    Statement *assign = ast_create_assignment(
        ast_create_identifier("x"),
        ast_create_integer(10)
    );

    if (assign == NULL || ast_sequence_append(program, assign) != 0) {
        ast_destroy_stmt(assign);
        ast_destroy_stmt(program);
        return EXIT_FAILURE;
    }

    // while (x < 20) { x = x + 1; }
    Statement *body = ast_create_sequence();

    if (body == NULL) {
        ast_destroy_stmt(program);
        return EXIT_FAILURE;
    }

    Statement *increment = ast_create_assignment(
        ast_create_identifier("x"),
        ast_create_binary(
            TOKEN_PLUS,
            ast_create_identifier("x"),
            ast_create_integer(1)
        )
    );

    if (increment == NULL || ast_sequence_append(body, increment) != 0) {
        ast_destroy_stmt(increment);
        ast_destroy_stmt(body);
        ast_destroy_stmt(program);
        return EXIT_FAILURE;
    }

    Statement *loop = ast_create_while(
        ast_create_binary(
            TOKEN_LT,
            ast_create_identifier("x"),
            ast_create_integer(20)
        ),
        body
    );

    if (loop == NULL || ast_sequence_append(program, loop) != 0) {
        ast_destroy_stmt(loop);
        ast_destroy_stmt(program);
        return EXIT_FAILURE;
    }

    // if (x == 20) { x = 0; } else { x = 10; }
    Statement *then_branch = ast_create_sequence();
    Statement *else_branch = ast_create_sequence();

    if (then_branch == NULL || else_branch == NULL) {
        ast_destroy_stmt(then_branch);
        ast_destroy_stmt(else_branch);
        ast_destroy_stmt(program);
        return EXIT_FAILURE;
    }

    Statement *then_assign = ast_create_assignment(
        ast_create_identifier("x"),
        ast_create_integer(0)
    );

    Statement *else_assign = ast_create_assignment(
        ast_create_identifier("x"),
        ast_create_integer(10)
    );

    if (then_assign == NULL || else_assign == NULL ||
        ast_sequence_append(then_branch, then_assign) != 0 ||
        ast_sequence_append(else_branch, else_assign) != 0) {
        ast_destroy_stmt(then_assign);
        ast_destroy_stmt(else_assign);
        ast_destroy_stmt(then_branch);
        ast_destroy_stmt(else_branch);
        ast_destroy_stmt(program);
        return EXIT_FAILURE;
    }

    Statement *if_stmt = ast_create_if(
        ast_create_binary(
            TOKEN_EQ,
            ast_create_identifier("x"),
            ast_create_integer(20)
        ),
        then_branch,
        else_branch
    );

    if (if_stmt == NULL || ast_sequence_append(program, if_stmt) != 0) {
        ast_destroy_stmt(if_stmt);
        ast_destroy_stmt(program);
        return EXIT_FAILURE;
    }

    // Print and clean up
    ast_print_statement(program);
    ast_destroy_stmt(program);

    return EXIT_SUCCESS;
}