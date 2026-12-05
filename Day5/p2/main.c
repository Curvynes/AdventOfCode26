
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

#define MAX 10000
#define MAX_BUTTONS 100

typedef struct {
    int type;
    int a, b;
} Button;

#define APPEND 1
#define MULT 2
#define DIV 3
#define REPLACE 4
#define OCT 5
#define BKSP 6

int apply(int x, Button b) {
    int result = x;

    switch (b.type) {
        case APPEND: {
            int p = 10;
            int a = b.a;

            while (a >= 10) {
                p *= 10;
                a /= 10;
            }

            result = (x == 0) ? b.a : x * p + b.a;
            break;
        }

        case MULT:
            result = x * b.a;
            break;

        case DIV:
            result = x / b.a;
            break;

        case REPLACE: {
            char s[10], r[10];
            sprintf(s, "%d", x);

            for (int i = 0; s[i]; i++)
                r[i] = (s[i] - '0' == b.a) ? '0' + b.b : s[i];

            r[strlen(s)] = '\0';
            result = atoi(r);
            break;
        }

        case OCT: {
            result = 0;
            int p = 1;

            while (x > 0) {
                result += (x % 8) * p;
                x /= 8;
                p *= 10;
            }
            break;
        }

        case BKSP:
            result = x / 10;
            break;
    }

    return result;
}

int main(void) {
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
            b.a = atoi(s + 2);
        } else if (s[1] == '/') {
            b.type = DIV;
            b.a = atoi(s + 2);
        } else if (strstr(s, "->")) {
            b.type = REPLACE;
            char *p = strstr(s, "->");
            b.a = atoi(s + 1);
            b.b = atoi(p + 2);
        } else {
            b.type = APPEND;
            b.a = atoi(s + 1);
        }

        buttons[n++] = b;
    }

    fclose(f);

    int visited[MAX] = {0};
    int queue[MAX];
    int front = 0, back = 0;

    visited[0] = 1;
    queue[back++] = 0;

    while (front < back) {
        int x = queue[front++];

        for (int i = 0; i < n; i++) {
            int y = apply(x, buttons[i]);

            if (y < 0 || y >= MAX)
                continue;

            if (!visited[y]) {
                visited[y] = 1;
                queue[back++] = y;
            }
        }
    }

    long long sum = 0;

    for (int i = 0; i < MAX; i++)
        if (visited[i])
            sum += i;

    printf("%lld\n", sum);

    return 0;
}
