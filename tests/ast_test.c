#include <stdlib.h>
#include <stdio.h>
#include <string.h>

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
