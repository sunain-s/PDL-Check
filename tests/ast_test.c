#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

#include "ast_expr.h"
#include "ast_stmt.h"

//-------------------------------------------------------------------------------------------------
// Test helpers

static int tests_run = 0;
static int tests_failed = 0;

#define ASSERT_TRUE(condition) \
    do { \
        tests_run++; \
        if (!(condition)) { \
            fprintf(stderr, "FAIL: %s:%d: %s\n", __FILE__, __LINE__, #condition); \
            tests_failed++; \
            return; \
        } \
    } while (0)

#define ASSERT_INT(expected, actual) \
    do { \
        tests_run++; \
        if ((expected) != (actual)) { \
            fprintf(stderr, "FAIL: %s:%d: Expected %d, got %d\n", __FILE__, __LINE__, (expected), (actual)); \
            tests_failed++; \
            return; \
        } \
    } while (0)

#define ASSERT_SIZE(expected, actual) \
    do { \
        tests_run++; \
        if ((expected) != (actual)) { \
            fprintf(stderr, "FAIL: %s:%d: Expected %zu, got %zu\n", \
                __FILE__, __LINE__, (size_t)(expected), (size_t)(actual)); \
            tests_failed++; \
            return; \
        } \
    } while (0)

#define ASSERT_STRING(expected, actual) \
    do { \
        tests_run++; \
        if (strcmp((expected), (actual)) != 0) { \
            fprintf(stderr, "FAIL: %s:%d: Expected \"%s\", got \"%s\"\n", __FILE__, __LINE__, (expected), (actual)); \
            tests_failed++; \
            return; \
        } \
    } while (0)

//-------------------------------------------------------------------------------------------------
// Identifier Tests

static void test_create_identifier() {
    Expression *expr = ast_create_identifier("x");

    ASSERT_TRUE(expr != NULL);
    ASSERT_INT(EXPR_IDENTIFIER, expr->type);
    ASSERT_STRING("x", expr->identifier);

    ast_destroy_expr(expr);
}

static void test_create_empty_identifier() {
    Expression *expr = ast_create_identifier("");

    ASSERT_TRUE(expr != NULL);
    ASSERT_INT(EXPR_IDENTIFIER, expr->type);
    ASSERT_STRING("", expr->identifier);

    ast_destroy_expr(expr);
}

static void test_create_null_identifier() {
    Expression *expr = ast_create_identifier(NULL);

    ASSERT_TRUE(expr == NULL);
}

static void test_create_identifier_ownership() {
    char name[] = "variable";
    Expression *expr = ast_create_identifier(name);

    ASSERT_TRUE(expr != NULL);
    ASSERT_TRUE(expr->identifier != name);
    name[0] = 'X';
    ASSERT_STRING("variable", expr->identifier);

    ast_destroy_expr(expr);
}

static void test_create_long_identifier() {
    const char name[] = "this_is_a_long_identifier_for_testing_string_allocation_in_asts";
    Expression *expr = ast_create_identifier(name);

    ASSERT_TRUE(expr != NULL);
    ASSERT_STRING(name, expr->identifier);

    ast_destroy_expr(expr);
}

//-------------------------------------------------------------------------------------------------
// Integer Tests

static void test_create_integer() {
    Expression *expr = ast_create_integer(1);

    ASSERT_TRUE(expr != NULL);
    ASSERT_INT(EXPR_INTEGER, expr->type);
    ASSERT_INT(1, expr->integer_val);

    ast_destroy_expr(expr);
}

static void test_create_integer_zero() {
    Expression *expr = ast_create_integer(0);

    ASSERT_TRUE(expr != NULL);
    ASSERT_INT(EXPR_INTEGER, expr->type);
    ASSERT_INT(0, expr->integer_val);

    ast_destroy_expr(expr);
}

static void test_create_negative_integer() {
    Expression *expr = ast_create_integer(-1);

    ASSERT_TRUE(expr != NULL);
    ASSERT_INT(EXPR_INTEGER, expr->type);
    ASSERT_INT(-1, expr->integer_val);

    ast_destroy_expr(expr);
}

static void test_create_boundary_integers() {
    Expression *min_expr = ast_create_integer(INT_MIN);
    ASSERT_TRUE(min_expr != NULL);
    ASSERT_INT(EXPR_INTEGER, min_expr->type);
    ASSERT_INT(INT_MIN, min_expr->integer_val);

    Expression *max_expr = ast_create_integer(INT_MAX);
    ASSERT_TRUE(max_expr != NULL);
    ASSERT_INT(EXPR_INTEGER, max_expr->type);
    ASSERT_INT(INT_MAX, max_expr->integer_val);

    ast_destroy_expr(min_expr);
    ast_destroy_expr(max_expr);
}

//-------------------------------------------------------------------------------------------------
// Binary Expression Tests

static void test_create_binary_plus() {
    Expression *left = ast_create_integer(1);
    Expression *right = ast_create_integer(2);
    Expression *expr = ast_create_binary(TOKEN_PLUS, left, right);

    ASSERT_TRUE(expr != NULL);
    ASSERT_INT(EXPR_BINARY, expr->type);
    ASSERT_INT(TOKEN_PLUS, expr->Binary.op);
    ASSERT_TRUE(expr->Binary.left == left); // Test correct binary children as well
    ASSERT_TRUE(expr->Binary.right == right);

    ast_destroy_expr(expr);
}

static void test_create_binary_minus() {
    Expression *expr = ast_create_binary(TOKEN_MINUS, ast_create_integer(21), ast_create_integer(5));

    ASSERT_TRUE(expr != NULL);
    ASSERT_INT(TOKEN_MINUS, expr->Binary.op);

    ast_destroy_expr(expr);
}

static void test_create_binary_multiply() {
    Expression *expr = ast_create_binary(TOKEN_STAR, ast_create_integer(3), ast_create_integer(13));

    ASSERT_TRUE(expr != NULL);
    ASSERT_INT(TOKEN_STAR, expr->Binary.op);

    ast_destroy_expr(expr);
}

static void test_create_binary_divide() {
    Expression *expr = ast_create_binary(TOKEN_FSLASH, ast_create_integer(6), ast_create_integer(3));

    ASSERT_TRUE(expr != NULL);
    ASSERT_INT(TOKEN_FSLASH, expr->Binary.op);

    ast_destroy_expr(expr);
}

static void test_create_binary_comparison() {
    TokenType operators[] = {TOKEN_EQ, TOKEN_NEQ, TOKEN_LT, TOKEN_GT, TOKEN_LTE, TOKEN_GTE};
    size_t operators_length = sizeof(operators) / sizeof(operators[0]);
    for (size_t i = 0; i < operators_length; i++) {
        Expression *expr = ast_create_binary(operators[i], ast_create_integer(9), ast_create_integer(10));

        ASSERT_TRUE(expr != NULL);
        ASSERT_INT(operators[i], expr->Binary.op);

        ast_destroy_expr(expr);
    }
}

static void test_create_nested_binary() {
    Expression *left = ast_create_binary(TOKEN_STAR, ast_create_integer(7), ast_create_integer(2));
    Expression *right = ast_create_binary(TOKEN_MINUS, ast_create_integer(4), ast_create_integer(12));
    Expression *expr = ast_create_binary(TOKEN_PLUS, left, right);

    ASSERT_TRUE(expr != NULL);
    ASSERT_INT(EXPR_BINARY, expr->type);
    ASSERT_INT(TOKEN_PLUS, expr->Binary.op);
    ASSERT_INT(TOKEN_STAR, expr->Binary.left->Binary.op);
    ASSERT_INT(TOKEN_MINUS, expr->Binary.right->Binary.op);

    ast_destroy_expr(expr);
}

static void test_create_binary_null_left() {
    Expression *expr = ast_create_binary(TOKEN_PLUS, NULL, ast_create_integer(8));

    ASSERT_TRUE(expr != NULL);
    ASSERT_TRUE(expr->Binary.left == NULL);
    ASSERT_TRUE(expr->Binary.right != NULL);

    ast_destroy_expr(expr);
}

static void test_create_binary_null_right() {
    Expression *expr = ast_create_binary(TOKEN_PLUS, ast_create_integer(8), NULL);

    ASSERT_TRUE(expr != NULL);
    ASSERT_TRUE(expr->Binary.left != NULL);
    ASSERT_TRUE(expr->Binary.right == NULL);

    ast_destroy_expr(expr);
}

static void test_create_binary_null_children() {
    Expression *expr = ast_create_binary(TOKEN_PLUS, NULL, NULL);

    ASSERT_TRUE(expr != NULL);
    ASSERT_TRUE(expr->Binary.left == NULL);
    ASSERT_TRUE(expr->Binary.right == NULL);

    ast_destroy_expr(expr);
}

//-------------------------------------------------------------------------------------------------
// Assignment Statement Tests

static void test_create_assignment() {
    Expression *target = ast_create_identifier("x");
    Expression *value = ast_create_integer(1);
    Statement *stmt = ast_create_assignment(target, value);

    ASSERT_TRUE(stmt != NULL);
    ASSERT_INT(STMT_ASSIGN, stmt->type);
    ASSERT_TRUE(stmt->Assign.target == target);
    ASSERT_TRUE(stmt->Assign.value == value);

    ast_destroy_stmt(stmt);
}

static void test_create_assignment_null_children() {
    Statement *stmt = ast_create_assignment(NULL, NULL);

    ASSERT_TRUE(stmt != NULL);
    ASSERT_TRUE(stmt->Assign.target == NULL);
    ASSERT_TRUE(stmt->Assign.value == NULL);

    ast_destroy_stmt(stmt);
}

//-------------------------------------------------------------------------------------------------
// If Statement Tests

static void test_create_if() {
    Expression *condition = ast_create_identifier("x");
    Statement *then_branch = ast_create_assignment(ast_create_identifier("y"), ast_create_integer(1));
    Statement *else_branch = ast_create_assignment(ast_create_identifier("y"), ast_create_integer(100));
    Statement *stmt = ast_create_if(condition, then_branch, else_branch);

    ASSERT_TRUE(stmt != NULL);
    ASSERT_INT(STMT_IF, stmt->type);
    ASSERT_TRUE(stmt->If.condition == condition);
    ASSERT_TRUE(stmt->If.then_branch == then_branch);
    ASSERT_TRUE(stmt->If.else_branch == else_branch);

    ast_destroy_stmt(stmt);
}

static void test_create_if_without_else() {
    Statement *then_branch = ast_create_assignment(ast_create_identifier("x"), ast_create_integer(1));
    Statement *stmt = ast_create_if(ast_create_identifier("condition"), then_branch, NULL);

    ASSERT_TRUE(stmt != NULL);
    ASSERT_INT(STMT_IF, stmt->type);
    ASSERT_TRUE(stmt->If.else_branch == NULL);

    ast_destroy_stmt(stmt);
}

static void test_create_if_null_children() {
    Statement *stmt = ast_create_if(NULL, NULL, NULL);

    ASSERT_TRUE(stmt != NULL);
    ASSERT_TRUE(stmt->If.condition == NULL);
    ASSERT_TRUE(stmt->If.then_branch == NULL);
    ASSERT_TRUE(stmt->If.else_branch == NULL);

    ast_destroy_stmt(stmt);
}

//-------------------------------------------------------------------------------------------------
// While Statement Tests

static void test_create_while() {
    Expression *condition = ast_create_identifier("condition");
    Statement *body = ast_create_assignment(ast_create_identifier("x"), ast_create_integer(10));
    Statement *stmt = ast_create_while(condition, body);

    ASSERT_TRUE(stmt != NULL);
    ASSERT_INT(STMT_WHILE, stmt->type);
    ASSERT_TRUE(stmt->While.condition == condition);
    ASSERT_TRUE(stmt->While.body == body);

    ast_destroy_stmt(stmt);
}

static void test_create_while_null_children() {
    Statement *stmt = ast_create_while(NULL, NULL);

    ASSERT_TRUE(stmt != NULL);
    ASSERT_TRUE(stmt->While.condition == NULL);
    ASSERT_TRUE(stmt->While.body == NULL);

    ast_destroy_stmt(stmt);
}

//-------------------------------------------------------------------------------------------------
// Sequence Tests

static void test_create_sequence() {
    Statement *sequence = ast_create_sequence();

    ASSERT_TRUE(sequence != NULL);
    ASSERT_INT(STMT_SEQUENCE, sequence->type);
    ASSERT_TRUE(sequence->Sequence.statements == NULL);
    ASSERT_SIZE(0, sequence->Sequence.count);
    ASSERT_SIZE(0, sequence->Sequence.capacity);

    ast_destroy_stmt(sequence);
}

static void test_sequence_append() {
    Statement *sequence = ast_create_sequence();
    Statement *stmt = ast_create_assignment(ast_create_identifier("x"), ast_create_integer(11));

    ASSERT_TRUE(sequence != NULL);
    ASSERT_TRUE(stmt != NULL);
    ASSERT_SIZE(0, sequence->Sequence.count);
    ASSERT_SIZE(0, sequence->Sequence.capacity);
    
    ASSERT_INT(0, ast_sequence_append(sequence, stmt));
    ASSERT_SIZE(1, sequence->Sequence.count);
    ASSERT_SIZE(4, sequence->Sequence.capacity);
    ASSERT_TRUE(sequence->Sequence.statements[0] == stmt);

    ast_destroy_stmt(sequence);
}

static void test_sequence_append_multiple() {
    Statement *sequence = ast_create_sequence();
    ASSERT_TRUE(sequence != NULL);

    for (int i = 0; i < 4; i++) {
        Statement *stmt = ast_create_assignment(ast_create_identifier("x"), ast_create_integer(i));
        ASSERT_TRUE(stmt != NULL);
        ASSERT_INT(0, ast_sequence_append(sequence, stmt));
    }

    ASSERT_SIZE(4, sequence->Sequence.count);
    ASSERT_SIZE(4, sequence->Sequence.capacity);

    ast_destroy_stmt(sequence);
}

static void test_sequence_capacity_growth(void) {
    Statement *sequence = ast_create_sequence();
    ASSERT_TRUE(sequence != NULL);

    // 5 stmts to trigger first resize
    for (int i = 0; i < 5; i++) {
        Statement *stmt = ast_create_assignment(ast_create_identifier("x"), ast_create_integer(i));
        ASSERT_TRUE(stmt != NULL);
        ASSERT_INT(0, ast_sequence_append(sequence, stmt));
    }

    ASSERT_SIZE(5, sequence->Sequence.count);
    ASSERT_SIZE(8, sequence->Sequence.capacity);

    ast_destroy_stmt(sequence);
}

static void test_sequence_multiple_capacity_growth() {
    Statement *sequence = ast_create_sequence();
    ASSERT_TRUE(sequence != NULL);

    // Add 8 stmts to reach next capacity limit
    for (int i = 0; i < 8; i++) {
        Statement *stmt = ast_create_assignment(ast_create_identifier("x"), ast_create_integer(i));
        ASSERT_TRUE(stmt != NULL);
        ASSERT_INT(0, ast_sequence_append(sequence, stmt));
    }
    ASSERT_SIZE(8, sequence->Sequence.count);
    ASSERT_SIZE(8, sequence->Sequence.capacity);

    // Stmt to trigger second resize
    Statement *stmt = ast_create_assignment(ast_create_identifier("y"), ast_create_integer(99));
    ASSERT_TRUE(stmt != NULL);
    ASSERT_INT(0, ast_sequence_append(sequence, stmt));
    ASSERT_SIZE(9, sequence->Sequence.count);
    ASSERT_SIZE(16, sequence->Sequence.capacity);

    ast_destroy_stmt(sequence);
}

static void test_sequence_append_to_null_sequence() {
    Statement *stmt = ast_create_assignment(ast_create_identifier("x"), ast_create_integer(1));

    ASSERT_TRUE(stmt != NULL);
    ASSERT_INT(-1, ast_sequence_append(NULL, stmt));

    ast_destroy_stmt(stmt);
}

static void test_sequence_append_null_statement() {
    Statement *sequence = ast_create_sequence();
    
    ASSERT_TRUE(sequence != NULL);
    ASSERT_INT(-1, ast_sequence_append(sequence, NULL));

    ast_destroy_stmt(sequence);
}

static void test_sequence_append_to_non_sequence() {
    Statement *stmt = ast_create_assignment(NULL, NULL); // Valid empty stmt
    Statement *child = ast_create_assignment(NULL, NULL); // Valid empty stmt

    ASSERT_TRUE(stmt != NULL);
    ASSERT_TRUE(child != NULL);
    ASSERT_INT(-1, ast_sequence_append(stmt, child));

    ast_destroy_stmt(stmt);
    ast_destroy_stmt(child);
}

//-------------------------------------------------------------------------------------------------
// Destructor NULL Tests
// Only explicitly test the NULL edge case, as all standard destruction occurs in the above tests
// Rely on compiler flags for memory leakage detection -- USE THE MAKEFILE TO RUN TESTS

static void test_destroy_null_expression() {
    ast_destroy_expr(NULL);
}

static void test_destroy_null_statement() {
    ast_destroy_stmt(NULL);
}

//-------------------------------------------------------------------------------------------------
// Test runner

typedef void (*TestFunction)();

typedef struct {
    const char *name;
    TestFunction function;
} Test;

static Test tests[] = {
    {"create identifier", test_create_identifier},
    {"create empty identifier", test_create_empty_identifier},
    {"reject null identifier", test_create_null_identifier},
    {"copy identifier ownership", test_create_identifier_ownership},
    {"create long identifier", test_create_long_identifier},

    {"create integer", test_create_integer},
    {"create integer zero", test_create_integer_zero},
    {"create negative integer", test_create_negative_integer},
    {"create boundary integers", test_create_boundary_integers},

    {"create binary plus", test_create_binary_plus},
    {"create binary minus", test_create_binary_minus},
    {"create binary multiply", test_create_binary_multiply},
    {"create binary divide", test_create_binary_divide},
    {"create binary comparison", test_create_binary_comparison},
    {"create nested binary", test_create_nested_binary},
    {"create null left child binary", test_create_binary_null_left},
    {"create null right child binary", test_create_binary_null_right},
    {"create null children binary", test_create_binary_null_children},

    {"create assignment", test_create_assignment},
    {"create assignment with null children", test_create_assignment_null_children},
    {"create if", test_create_if},
    {"create if without else", test_create_if_without_else},
    {"create if with null children", test_create_if_null_children},
    {"create while", test_create_while},
    {"create while with null children", test_create_while_null_children},

    {"create sequence", test_create_sequence},
    {"append to sequence", test_sequence_append},
    {"append multiple statements to sequence", test_sequence_append_multiple},
    {"grow sequence capacity", test_sequence_capacity_growth},
    {"grow sequence capacity multiple times", test_sequence_multiple_capacity_growth},
    {"reject null sequence", test_sequence_append_to_null_sequence},
    {"reject null statement", test_sequence_append_null_statement},
    {"reject append to non-sequence", test_sequence_append_to_non_sequence},

    {"destroy null expression", test_destroy_null_expression},
    {"destroy null statement", test_destroy_null_statement}
};

int main() {
    size_t test_count = sizeof(tests) / sizeof(tests[0]);
    for (size_t i = 0; i < test_count; i++) {
        int failures_before = tests_failed;
        tests[i].function();

        if (tests_failed == failures_before) {
            printf("PASS: %s\n", tests[i].name);
        }
    }
    printf("\n%d assertions, %d failed\n", tests_run, tests_failed);
    return tests_failed == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}