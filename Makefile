# PDL-Check Makefile

# Compiler and flags
CC ?= gcc
CFLAGS ?= -std=c11 -Wall -Wextra -O2
INCLUDES := -Iinclude

# Sanitiser configuration: TESTS ONLY (POSIX)
SANITIZE ?= 1

# Disable sanitisers on native Windows and Cygwin
ifeq ($(OS),Windows_NT)
    SANITIZE := 0
else ifeq ($(shell uname -s 2>/dev/null),CYGWIN*)
    SANITIZE := 0
endif

ifeq ($(SANITIZE),1)
    SANITIZER_FLAGS := -g -O1 -fsanitize=address -fno-omit-frame-pointer
else
    SANITIZER_FLAGS :=
endif

# Paths and targets
SRCDIR := src
BINDIR := bin
BUILDDIR := $(BINDIR)/build
OBJDIR := $(BUILDDIR)/obj
DEPDIR := $(BUILDDIR)/dep

# Sanitizer-instrumented test objs
TEST_OBJDIR := $(BUILDDIR)/test_obj
TEST_DEPDIR := $(BUILDDIR)/test_dep

TARGET := $(BINDIR)/pdlcheck
TESTDIR := $(BINDIR)/tests
TEST_SRCS := $(wildcard tests/*_test.c)
TEST_TARGETS := $(TEST_SRCS:tests/%.c=$(TESTDIR)/%)

# Source files
SRCS := \
	$(SRCDIR)/main.c \
	$(SRCDIR)/lexer.c \
	$(SRCDIR)/ast_expr.c \
	$(SRCDIR)/ast_stmt.c

# Test object files
TEST_OBJS := \
	$(TEST_OBJDIR)/lexer.o \
	$(TEST_OBJDIR)/ast_expr.o \
	$(TEST_OBJDIR)/ast_stmt.o

# Convert src/*.c -> bin/build/obj/*.o
OBJS := $(SRCS:$(SRCDIR)/%.c=$(OBJDIR)/%.o)

# Convert src/*.c -> bin/build/dep/*.d
DEPS := $(SRCS:$(SRCDIR)/%.c=$(DEPDIR)/%.d)

# Test dependency files
TEST_DEPS := $(TEST_OBJS:$(TEST_OBJDIR)/%.o=$(TEST_DEPDIR)/%.d)

.PHONY: all build run test clean distclean rebuild

# Default target
all: $(TARGET)

# Explicit build target
build: $(TARGET)

# Link
$(TARGET): $(OBJS)
	@mkdir -p $(BINDIR)
	@echo "Linking PDL-Check"
	@$(CC) $(OBJS) -o $@
	@echo "Build complete: $(TARGET)"

# Compile source files
$(OBJDIR)/%.o: $(SRCDIR)/%.c
	@mkdir -p $(dir $@) $(dir $(DEPDIR)/$*.d)
	@echo "Compiling $<"
	@$(CC) $(CFLAGS) $(INCLUDES) \
		-MMD -MP \
		-MF $(DEPDIR)/$*.d \
		-c $< -o $@

# Include generated dependency files
-include $(DEPS)

# Run
run: $(TARGET)
	@echo "Running PDL-Check"
	@./$(TARGET)

# Compile shared implementation modules for tests
$(TEST_OBJDIR)/%.o: $(SRCDIR)/%.c
	@mkdir -p $(dir $@) $(dir $(TEST_DEPDIR)/$*.d)
	@echo "Compiling test module $<"
	@$(CC) $(CFLAGS) $(SANITIZER_FLAGS) $(INCLUDES) \
		-MMD -MP \
		-MF $(TEST_DEPDIR)/$*.d \
		-c $< -o $@

# Include test dependencies
-include $(TEST_DEPS)

# Build and run test programs
test: $(TEST_TARGETS)
	@for test in $(TEST_TARGETS); do \
		echo "Running $$test"; \
		if [ "$(SANITIZE)" = "1" ]; then \
			ASAN_OPTIONS=detect_leaks=1:halt_on_error=1 ./$$test || exit 1; \
		else \
			./$$test || exit 1; \
		fi; \
	done

# Link tests against shared implementation modules
$(TESTDIR)/%: tests/%.c $(TEST_OBJS)
	@mkdir -p $(TESTDIR)
	@echo "Building test $@"
	@$(CC) $(CFLAGS) $(SANITIZER_FLAGS) $(INCLUDES) $< $(TEST_OBJS) -o $@

# Remove intermediate build files
clean:
	@echo "Cleaning intermediate build artifacts"
	@rm -rf $(BUILDDIR)

# Remove everything built
distclean:
	@echo "Cleaning all build artifacts"
	@rm -rf $(BINDIR)

# Full rebuild
rebuild: distclean build
	@echo "Rebuild complete"
