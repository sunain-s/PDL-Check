#ifndef AST_STMT_H
#define AST_STMT_H

#include "ast.h"

Statement *ast_create_assignment(Expression *target, Expression *value);

Statement *ast_create_if(Expression *condition, Statement *then_branch, Statement *else_branch);

Statement *ast_create_while(Expression *condition, Statement *body);

Statement *ast_create_sequence(void);

int ast_sequence_append(Statement *sequence, Statement *stmt);

void ast_destroy_stmt(Statement *stmt);

void ast_print_statement(const Statement *stmt);

#endif