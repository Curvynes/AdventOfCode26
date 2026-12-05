
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <inttypes.h>

#define MAX_BUTTONS 100

typedef struct {
    int type;
    uint64_t a, b;
} Button;

#define APPEND 1
#define MULT 2
#define DIV 3
#define REPLACE 4
#define OCT 5
#define BKSP 6

uint64_t values[1000000];
uint64_t current[1000000];
uint64_t next[1000000];

int visitedCount = 1;

int contains(uint64_t x) {
    for (int i = 0; i < visitedCount; i++)
        if (values[i] == x)
            return 1;
    return 0;
}

uint64_t apply(uint64_t x, Button b) {
    if (b.type == APPEND) {
        uint64_t p = 10;
        uint64_t a = b.a;

        while (a >= 10) {
            p *= 10;
            a /= 10;
        }

        return x == 0 ? b.a : x * p + b.a;
    }

    if (b.type == MULT)
        return x * b.a;

    if (b.type == DIV)
        return x / b.a;

    if (b.type == BKSP)
        return x / 10;

    if (b.type == OCT) {
        uint64_t result = 0, p = 1;

        while (x) {
            result += (x % 8) * p;
            x /= 8;
            p *= 10;
        }

        return result;
    }

    if (b.type == REPLACE) {
        char s[32], result[32];
        sprintf(s, "%" PRIu64, x);

        for (int i = 0; s[i]; i++)
            result[i] = (s[i] - '0' == b.a)
                      ? '0' + b.b : s[i];

        result[strlen(s)] = '\0';
        return strtoull(result, NULL, 10);
    }

    return x;
}

int main() {
    FILE *f = fopen("C:\\AdventOfCode26\\Day5\\input.txt", "r");
    if (!f) return 1;

    Button buttons[MAX_BUTTONS];
    int n = 0;
    char s[100];

    while (fscanf(f, "%99s", s) == 1) {
        Button b = {0};

        if (!strcmp(s, "[oct]")) {
            b.type = OCT;
        } else if (!strcmp(s, "[bksp]")) {
            b.type = BKSP;
        } else if (s[1] == '*') {
            b.type = MULT;
            b.a = strtoull(s + 2, NULL, 10);
        } else if (s[1] == '/') {
            b.type = DIV;
            b.a = strtoull(s + 2, NULL, 10);
        } else if (strstr(s, "->")) {
            b.type = REPLACE;
            char *p = strstr(s, "->");
            b.a = strtoull(s + 1, NULL, 10);
            b.b = strtoull(p + 2, NULL, 10);
        } else {
            b.type = APPEND;
            b.a = strtoull(s + 1, NULL, 10);
        }

        buttons[n++] = b;
    }

    fclose(f);

    values[0] = 0;
    current[0] = 0;
    int currentCount = 1;

    for (int depth = 0; depth < 3; depth++) {
        int nextCount = 0;

        for (int i = 0; i < currentCount; i++) {
            for (int j = 0; j < n; j++) {
                uint64_t v = apply(current[i], buttons[j]);

                if (!contains(v)) {
                    values[visitedCount++] = v;
                    next[nextCount++] = v;
                }
            }
        }

        memcpy(current, next, nextCount * sizeof(uint64_t));
        currentCount = nextCount;
    }

    uint64_t sum = 0;

    for (int i = 0; i < visitedCount; i++)
        sum += values[i];

    printf("%" PRIu64 "\n", sum);

    return 0;
}
