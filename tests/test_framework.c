#include "test_framework.h"

test_case_t g_tests[MAX_TESTS];
int g_test_count = 0;
int g_tests_passed = 0;

void test_runner_register(const char *name, void (*func)(void))
{
    if (g_test_count < MAX_TESTS) {
        g_tests[g_test_count].name = name;
        g_tests[g_test_count].func = func;
        g_tests[g_test_count].passed = 1;
        g_test_count++;
    }
}

void test_runner_init(void)
{
    g_test_count = 0;
    g_tests_passed = 0;
}

int test_runner_run(void)
{
    printf("\n========================================\n");
    printf("Running %d test(s)\n", g_test_count);
    printf("========================================\n");

    for (int i = 0; i < g_test_count; i++) {
        printf("Test %d: %s\n", i + 1, g_tests[i].name);
        g_tests[i].passed = 1;
        g_tests[i].func();
        if (g_tests[i].passed) {
            g_tests_passed++;
            printf("  Result: PASSED\n");
        } else {
            printf("  Result: FAILED\n");
        }
    }

    printf("========================================\n");
    printf("Results: %d/%d tests passed\n", g_tests_passed, g_test_count);
    printf("========================================\n\n");

    return (g_tests_passed == g_test_count) ? 0 : 1;
}