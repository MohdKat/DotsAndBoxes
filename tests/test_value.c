
#include <stdio.h>
#include "strategy.h"

static int tests_run = 0;
static int tests_failed = 0;

static void check_value(const char *name,
                        const Component comps[],
                        int n,
                        int expected)
{
    int actual = strategy_value(comps, n);
    tests_run++;

    if (actual == expected) {
        printf("PASS: %s (value = %d)\n", name, actual);
    } else {
        printf("FAIL: %s (expected %d, got %d)\n",
               name, expected, actual);
        tests_failed++;
    }
}

static int calculate_c(const Component comps[], int n)
{
    if (n == 0)
        return 0;

    int boxes = 0;
    int long_chains = 0;
    int loops = 0;
    int only_three_chains = 1;
    int only_loops = 1;

    for (int i = 0; i < n; i++) {
        boxes += comps[i].size;

        if (comps[i].type == COMP_LONG_CHAIN) {
            long_chains++;
            only_loops = 0;

            if (comps[i].size != 3)
                only_three_chains = 0;
        } else if (comps[i].type == COMP_LOOP) {
            loops++;
        }
    }

    int terminal_bonus;

    if (only_loops) {
        terminal_bonus = 8;
    } else if (loops > 0 && only_three_chains) {
        terminal_bonus = 6;
    } else {
        terminal_bonus = 4;
    }

    return boxes - 4 * long_chains - 8 * loops
           + terminal_bonus;
}

static void check_theorem(const char *name,
                          const Component comps[],
                          int n)
{
    int value = strategy_value(comps, n);
    int c = calculate_c(comps, n);

    int value_condition = (value > 4);
    int c_condition = (c > 4);

    tests_run++;

    if (value_condition == c_condition) {
        printf("PASS: %s (v = %d, c = %d)\n",
               name, value, c);
    } else {
        printf("FAIL: %s (v = %d, c = %d)\n",
               name, value, c);
        tests_failed++;
    }
}

int main(void)
{
    /* Published values for zero to seven 3-chains. */
    Component chains[7];

    for (int i = 0; i < 7; i++) {
        chains[i].size = 3;
        chains[i].type = COMP_LONG_CHAIN;
        chains[i].open_move = (Move){-1, -1, -1, -1};
    }

    const int expected[] = {
        0, 3, 2, 1, 2, 1, 2, 1
    };

    for (int n = 0; n <= 7; n++) {
        check_value("Three-chain position",
                    chains, n, expected[n]);
    }

    /* Published mixed position. */
    Component mixed[] = {
        {3, COMP_LONG_CHAIN, {-1, -1, -1, -1}},
        {4, COMP_LOOP,       {-1, -1, -1, -1}},
        {8, COMP_LOOP,       {-1, -1, -1, -1}},
        {8, COMP_LOOP,       {-1, -1, -1, -1}}
    };

    check_value("3-chain, 4-loop and two 8-loops",
                mixed, 4, 1);

    /* The best first move is opening the 4-loop. */
    int opening = strategy_choose_open(mixed, 4);
    tests_run++;

    if (opening == 1) {
        printf("PASS: Open the 4-loop first\n");
    } else {
        printf("FAIL: Expected opening index 1, got %d\n",
               opening);
        tests_failed++;
    }

    /* Theorem 1.4: v > 4 exactly when c > 4.
       These positions contain only long chains and loops. */

    Component empty[] = {};
    check_theorem("Empty position", NULL, 0);

    Component only_loop[] = {
        {4, COMP_LOOP, {-1, -1, -1, -1}}
    };
    check_theorem("One 4-loop", only_loop, 1);

    Component two_loops[] = {
        {4, COMP_LOOP, {-1, -1, -1, -1}},
        {8, COMP_LOOP, {-1, -1, -1, -1}}
    };
    check_theorem("Two loops", two_loops, 2);

    Component three_chains[] = {
        {3, COMP_LONG_CHAIN, {-1, -1, -1, -1}},
        {3, COMP_LONG_CHAIN, {-1, -1, -1, -1}},
        {3, COMP_LONG_CHAIN, {-1, -1, -1, -1}}
    };
    check_theorem("Three 3-chains", three_chains, 3);

    Component chain_and_loop[] = {
        {3, COMP_LONG_CHAIN, {-1, -1, -1, -1}},
        {4, COMP_LOOP, {-1, -1, -1, -1}}
    };
    check_theorem("3-chain and 4-loop", chain_and_loop, 2);

    Component longer_chains[] = {
        {4, COMP_LONG_CHAIN, {-1, -1, -1, -1}},
        {5, COMP_LONG_CHAIN, {-1, -1, -1, -1}},
        {6, COMP_LONG_CHAIN, {-1, -1, -1, -1}}
    };
    check_theorem("Different long chains", longer_chains, 3);

    Component loops_and_three_chains[] = {
        {3, COMP_LONG_CHAIN, {-1, -1, -1, -1}},
        {3, COMP_LONG_CHAIN, {-1, -1, -1, -1}},
        {4, COMP_LOOP, {-1, -1, -1, -1}},
        {8, COMP_LOOP, {-1, -1, -1, -1}}
    };
    check_theorem("Loops and only 3-chains",
                  loops_and_three_chains, 4);

    Component mixed_lengths[] = {
        {3, COMP_LONG_CHAIN, {-1, -1, -1, -1}},
        {5, COMP_LONG_CHAIN, {-1, -1, -1, -1}},
        {4, COMP_LOOP, {-1, -1, -1, -1}},
        {6, COMP_LOOP, {-1, -1, -1, -1}}
    };
    check_theorem("Loops and different chain lengths",
                  mixed_lengths, 4);

    /* Example 1.2: five 3-chains, one 4-loop,
       and one 8-loop give c = -3. */
    Component example_1_2[] = {
        {3, COMP_LONG_CHAIN, {-1, -1, -1, -1}},
        {3, COMP_LONG_CHAIN, {-1, -1, -1, -1}},
        {3, COMP_LONG_CHAIN, {-1, -1, -1, -1}},
        {3, COMP_LONG_CHAIN, {-1, -1, -1, -1}},
        {3, COMP_LONG_CHAIN, {-1, -1, -1, -1}},
        {4, COMP_LOOP, {-1, -1, -1, -1}},
        {8, COMP_LOOP, {-1, -1, -1, -1}}
    };

    int example_c = calculate_c(example_1_2, 7);
    tests_run++;

    if (example_c == -3) {
        printf("PASS: Example 1.2 (c = -3)\n");
    } else {
        printf("FAIL: Example 1.2 (expected c = -3, got %d)\n",
               example_c);
        tests_failed++;
    }

    printf("\n============================\n");
    printf("Tests run: %d\n", tests_run);
    printf("Tests failed: %d\n", tests_failed);
    printf("============================\n");

    return tests_failed == 0 ? 0 : 1;
}
