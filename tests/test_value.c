#include <stdio.h>
#include "strategy.h"

int passed = 0;
int failed = 0;

void check_value(const char *name, const Component comps[],
                 int n, int expected)
{
    int actual = strategy_value(comps, n);

    if (actual == expected) {
        printf("PASS: %s\n", name);
        passed++;
    } else {
        printf("FAIL: %s | Expected: %d, Got: %d\n",
               name, expected, actual);
        failed++;
    }
}

int main(void)
{
    printf("===== STRATEGY VALUE TESTS =====\n\n");

/* Test 1: Two 3-chains have value 2. */
Component two_chains[2] = {0};

for (int i = 0; i < 2; i++) {
    two_chains[i].size = 3;
    two_chains[i].type = LONG_CHAIN;
}

check_value("Two 3-chains", two_chains, 2, 2);


/* Test 2: Zero to seven 3-chains. */
int expected_values[] = {0, 3, 2, 1, 2, 1, 2, 1};

Component chains[7] = {0};

for (int i = 0; i < 7; i++) {
    chains[i].size = 3;
    chains[i].type = LONG_CHAIN;
}

for (int n = 0; n <= 7; n++) {
    char name[50];
    sprintf(name, "%d three-chains", n);

    check_value(name, chains, n, expected_values[n]);
}
    printf("\n===== TEST SUMMARY =====\n");
    printf("Passed: %d\n", passed);
    printf("Failed: %d\n", failed);

    return failed == 0 ? 0 : 1;
}