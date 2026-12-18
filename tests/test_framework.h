#ifndef TEST_FRAMEWORK_H
#define TEST_FRAMEWORK_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TESTS 100

typedef struct {
    const char *name;
    void (*func)(void);
    int passed;
} test_case_t;

extern test_case_t g_tests[];
extern int g_test_count;
extern int g_tests_passed;

#define TEST(name) static void test_##name(void)

#define RUN_TEST(name) do { \
    printf("  Running %s... ", #name); \
    fflush(stdout); \
    test_##name(); \
    if (g_tests[g_test_count - 1].passed) { \
        printf("PASSED\n"); \
        g_tests_passed++; \
    } else { \
        printf("FAILED\n"); \
    } \
} while(0)

#define ASSERT(condition, msg) do { \
    if (!(condition)) { \
        printf("FAIL: %s (line %d)\n", msg, __LINE__); \
        g_tests[g_test_count - 1].passed = 0; \
        return; \
    } \
} while(0)

#define ASSERT_EQ(a, b, msg) do { \
    if ((a) != (b)) { \
        printf("FAIL: %s (expected %ld, got %ld) (line %d)\n", msg, (long)(b), (long)(a), __LINE__); \
        g_tests[g_test_count - 1].passed = 0; \
        return; \
    } \
} while(0)

#define ASSERT_STR_EQ(a, b, msg) do { \
    if (strcmp((a), (b)) != 0) { \
        printf("FAIL: %s (expected '%s', got '%s') (line %d)\n", msg, (b), (a), __LINE__); \
        g_tests[g_test_count - 1].passed = 0; \
        return; \
    } \
} while(0)

void test_runner_register(const char *name, void (*func)(void));

#define REGISTER_TEST(name) test_runner_register(#name, test_##name)

void test_runner_init(void);
int test_runner_run(void);

#endif /* TEST_FRAMEWORK_H */