#ifndef AST_EXPR_H
#define AST_EXPR_H

#include "ast.h"

Expression *ast_create_integer(int value);

Expression *ast_create_identifier(const char *name);

Expression *ast_create_binary(TokenType op, Expression *left, Expression *right);

void ast_destroy_expr(Expression *expr);

void ast_print_expression(const Expression *expr);

#endif