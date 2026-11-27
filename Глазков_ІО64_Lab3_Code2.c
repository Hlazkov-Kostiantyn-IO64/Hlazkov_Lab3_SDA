#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef long long value_t;

typedef struct Node {
    value_t value;
    struct Node *next;
} Node;

static Node *top = NULL;

int is_empty(void)
{
    return top == NULL;
}

int is_full(void)
{
    return 0;
}

int push(value_t value)
{
    int ok = 0;
    Node *node = (Node *)malloc(sizeof(Node));

    if (node == NULL) {
        printf("Error: memory allocation failed\n");
    } else {
        node->value = value;
        node->next = top;
        top = node;
        ok = 1;
    }
    return ok;
}

int pop(value_t *value)
{
    int ok = 0;
    Node *node = NULL;

    if (is_empty()) {
        printf("Error: stack is empty\n");
    } else {
        node = top;
        *value = node->value;
        top = node->next;
        free(node);
        ok = 1;
    }
    return ok;
}

int peek(value_t *value)
{
    int ok = 0;

    if (is_empty()) {
        printf("Error: stack is empty\n");
    } else {
        *value = top->value;
        ok = 1;
    }
    return ok;
}

void stack_clear(void)
{
    Node *node = NULL;

    while (top != NULL) {
        node = top;
        top = top->next;
        free(node);
    }
}

#define MAX_EXPR      512
#define MAX_TOKEN_LEN 9

static int is_operator(char c)
{
    return c == '+' || c == '-' || c == '*' || c == '/';
}

static int is_number(const char *token, int len)
{
    int result = 1;

    for (int i = 0; i < len; i++) {
        if (token[i] < '0' || token[i] > '9') {
            result = 0;
        }
    }
    return result;
}

int evaluate(const char *expr, value_t *result)
{
    int ok = 1;
    int pos = 0;
    int len = 0;
    value_t a = 0;
    value_t b = 0;
    value_t res = 0;
    value_t tmp = 0;
    char token[MAX_TOKEN_LEN + 1];

    stack_clear();

    while (ok && expr[pos] != '\0') {
        if (expr[pos] == ' ' || expr[pos] == '\t') {
            pos++;
        } else {
            len = 0;
            while (expr[pos] != '\0' && expr[pos] != ' ' && expr[pos] != '\t') {
                if (len < MAX_TOKEN_LEN) {
                    token[len] = expr[pos];
                }
                len++;
                pos++;
            }

            if (len == 1 && is_operator(token[0])) {
                if (!pop(&b) || !pop(&a)) {
                    ok = 0;
                } else {
                    switch (token[0]) {
                        case '+': res = a + b; break;
                        case '-': res = a - b; break;
                        case '*': res = a * b; break;
                        default:
                            if (b == 0) {
                                printf("Error: division by zero\n");
                                ok = 0;
                            } else {
                                res = a / b;
                            }
                            break;
                    }
                    if (ok && !push(res)) {
                        ok = 0;
                    }
                }
            } else if (len <= MAX_TOKEN_LEN && is_number(token, len)) {
                res = 0;
                for (int i = 0; i < len; i++) {
                    res = res * 10 + (token[i] - '0');
                }
                if (!push(res)) {
                    ok = 0;
                }
            } else {
                printf("Error: invalid token at position %d\n", pos - len + 1);
                ok = 0;
            }
        }
    }

    if (ok) {
        if (is_empty()) {
            printf("Error: empty expression\n");
            ok = 0;
        } else {
            peek(&res);
            pop(&tmp);
            if (!is_empty()) {
                printf("Error: too many operands\n");
                ok = 0;
            } else {
                *result = res;
            }
        }
    }

    return ok;
}

int main(void)
{
    char line[MAX_EXPR];
    value_t result = 0;
    int running = 1;

    printf("Postfix expression evaluator (empty line - exit)\n");

    while (running) {
        printf("> ");
        if (fgets(line, sizeof(line), stdin) == NULL) {
            running = 0;
        } else {
            line[strcspn(line, "\r\n")] = '\0';
            if (line[0] == '\0') {
                running = 0;
            } else if (evaluate(line, &result)) {
                printf("Result: %lld\n", result);
            } else {
                printf("Evaluation failed\n");
            }
        }
    }

    stack_clear();
    return 0;
}