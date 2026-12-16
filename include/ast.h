#ifndef AST_H
#define AST_H

#include "lexer.h"

//-------------------------------------------------------------------------------------------------
// Expression

typedef enum{
    EXPR_IDENTIFIER,
    EXPR_INTEGER,
    EXPR_BINARY
} ExpressionType;

typedef struct Expression Expression;

struct Expression {
    ExpressionType type;
    
    union {
        int integer_val;
        char *identifier;

        struct {
            TokenType op;
            Expression *left;
            Expression *right;
        } Binary;
    };
};

//-------------------------------------------------------------------------------------------------
// Statement

typedef enum {
    STMT_ASSIGN,
    STMT_IF,
    STMT_WHILE,
    STMT_SEQUENCE
} StatementType;

typedef struct Statement Statement;

struct Statement {
    StatementType type;

    union {
        struct {
            Expression *target;
            Expression *value;
        } Assign;

        struct {
            Expression *condition;
            Statement *then_branch;
            Statement *else_branch;
        } If;

        struct {
            Expression *condition;
            Statement *body;
        } While;

        struct {
            Statement **statements;
            size_t count;
            size_t capacity;
        } Sequence;
    };
};

#endif