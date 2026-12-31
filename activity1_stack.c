/* Activity 1: Stack Application - Balanced Parentheses */
#include <stdio.h>
#include <string.h>
#define MAX 200

char stack[MAX];
int top = -1;

void push(char ch) {
    if (top < MAX - 1) stack[++top] = ch;
}
char pop(void) {
    return (top >= 0) ? stack[top--] : '\0';
}
int matching(char open, char close) {
    return (open == '(' && close == ')') ||
           (open == '[' && close == ']') ||
           (open == '{' && close == '}');
}
int isBalanced(const char *exp) {
    top = -1;
    for (int i = 0; exp[i] != '\0'; i++) {
        char ch = exp[i];
        if (ch == '(' || ch == '[' || ch == '{') {
            if (top == MAX - 1) return 0;
            push(ch);
        } else if (ch == ')' || ch == ']' || ch == '}') {
            char open = pop();
            if (open == '\0' || !matching(open, ch)) return 0;
        }
    }
    return top == -1;
}
int main(void) {
    char expression[MAX];
    printf("Enter an expression: ");
    if (!fgets(expression, sizeof(expression), stdin)) return 1;
    expression[strcspn(expression, "\n")] = '\0';
    if (isBalanced(expression))
        printf("Parentheses are balanced.\n");
    else
        printf("Parentheses are not balanced.\n");
    return 0;
}