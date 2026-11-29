#include <ctype.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100

char infix[MAX], prefix[MAX], postfix[MAX], stack[MAX];
int top = -1, evalStack[MAX] = {0}, evalTop = -1;

void push(char ch) {
    if (top == MAX - 1) {
        printf("Stack Overflow\n");
        return;
    }
    stack[++top] = ch;
}

char pop(void) {
    if (top == -1) {
        return '\0';
    } return stack[top--];
}

char peek(void) {
    if (top == -1) {
        return '\0';
    } return stack[top];
}

int isEmpty(void) {
    return top == -1;
}

int precedence(char op) {
    switch (op) {
        case '^': return 3;
        case '*': case '/': return 2;
        case '+': case '-': return 1;
        default: return 0;
    }
}

void evalPush(int value) {
    if (evalTop == MAX - 1) {
        printf("Evaluation stack overflow\n");
        exit(EXIT_FAILURE);
    }
    evalStack[++evalTop] = value;
}

int evalPop(void) {
    if (evalTop == -1) {
        printf("Invalid expression\n");
        exit(EXIT_FAILURE);
    }
    return evalStack[evalTop--];
}

void readInfix(char infix[]) {
    printf("Enter infix expression: ");
    scanf("%99s", infix);
}

void infixToPostfix(char infix[], char postfix[]) {
    top = -1;
    int i = 0, j = 0;
    char ch;

    while ((ch = infix[i]) != '\0') {
        if (isalnum(ch)) {
            postfix[j++] = ch;
        }

        else if (ch == '(') {
            push(ch);
        }

        else if (ch == ')') {
            while (!isEmpty() && peek() != '(') {
                postfix[j++] = pop();
            } pop();
        }

        else {
            while (!isEmpty() &&
                ((precedence(peek()) > precedence(ch))
                    || (precedence(peek()) == precedence(ch) && ch != '^')) && peek() != '(') {
                        postfix[j++] = pop();
            } push(ch);
        }

        i++;
    }

    while (!isEmpty()) {
        postfix[j++] = pop();
    } postfix[j] = '\0';

    printf("Expression converted successfully!\n");
}

int evaluate(char postfix[]) {
    top = -1, evalTop = -1;
    int values[26] = {0};
    int entered[26] = {0};

    int i = 0;
    char ch;

    while ((ch = postfix[i]) != '\0') {
        if (isalpha(ch)) {
            int index = toupper(ch) - 'A';

            if (!entered[index]) {
                printf("Enter value of %c: ", ch);
                scanf("%d", &values[index]);
                entered[index] = 1;
            }

            evalPush(values[index]);
        } else {
            int b = evalPop();
            int a = evalPop();

            switch (postfix[i]) {
                case '+':
                    evalPush(a+b);
                    break;
                case '-':
                    evalPush(a-b);
                    break;
                case '*':
                    evalPush(a*b);
                    break;
                case '/':
                    if (b != 0) {
                        evalPush(a/b);
                        break;
                    }
                    printf("ERROR: Division by zero encountered");
                    exit(EXIT_FAILURE);
                case '^':
                    evalPush((int) pow(a, b));
                    break;
            }
        }
        i++;
    }
    return evalPop();
}

void infixToPrefix(char infix[]) {
    top = -1;
    int j = 0, i;

    for (i = strlen(infix) - 1; i >= 0; i--) {
        char ch = infix[i];
        if (isalnum(ch)) {
            prefix[j++] = ch;
        } else if (ch == ')') {
            push(ch);
        } else if (ch == '(') {
            while (!isEmpty() && peek() != ')') {
                prefix[j++] = pop();
            } pop();
        } else {
            while (!isEmpty() &&
                ((precedence(peek()) > precedence(ch))
                    || (precedence(peek()) == precedence(ch) && ch == '^')) && peek() != ')') {
                        prefix[j++] = pop();
            } push(ch);
        }
    }

    while (!isEmpty()) {
        prefix[j++] = pop();
    } prefix[j] = '\0';

    char temp[MAX], ch;
    strcpy(temp, prefix);

    for (int i = strlen(temp) - 1, j = 0; i >= 0; i--) {
        char ch = temp[i];
        prefix[j++] = ch;
    } prefix[j] = '\0';

    printf("Expression converted successfully!\n");
}

int prefixEvaluator(char prefix[]) {
    top = -1, evalTop = -1;
    int values[26] = {0};
    int entered[26] = {0};

    int i;
    char ch;

    for (i = strlen(prefix) - 1; i >= 0; i--) {
        ch = prefix[i];

        if (isalpha(ch)) {
            int index = toupper(ch) - 'A';

            if (!entered[index]) {
                printf("Enter value of %c: ", ch);
                scanf("%d", &values[index]);
                entered[index] = 1;
            }

            evalPush(values[index]);
        } else {
            int a = evalPop();
            int b = evalPop();

            switch (ch) {
                case '+':
                    evalPush(a+b);
                    break;
                case '-':
                    evalPush(a-b);
                    break;
                case '*':
                    evalPush(a*b);
                    break;
                case '/':
                    if (b != 0) {
                        evalPush(a/b);
                        break;
                    }
                    printf("ERROR: Division by zero encountered");
                    exit(EXIT_FAILURE);
                case '^':
                    evalPush((int) pow(a, b));
                    break;
            }
        }
    }
    return evalPop();
}

int main(void) {
    int choice;
    int postfixReady = 0, prefixReady = 0;

    printf("\n===== INFIX CONVERTER & EVALUATOR =====\n");

    while (1) {
        printf("----------------------------------------\n");
        printf("1. Enter infix expression\n");
        printf("2. Convert to postfix\n");
        printf("3. Convert to prefix\n");
        printf("4. Evaluate postfix expression\n");
        printf("5. Evaluate prefix expression\n");
        printf("6. Display expressions\n");
        printf("7. Exit\n");
        printf("----------------------------------------\n");

        printf("Enter choice: ");
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input!\n");
            return 1;
        }

        printf("----------------------------------------\n");

        switch (choice) {
            case 1:
                readInfix(infix);
                postfixReady = 0;
                prefixReady = 0;
                break;

            case 2:
                if (infix[0] == '\0') {
                    printf("Enter an expression first!\n");
                    break;
                }

                infixToPostfix(infix, postfix);
                postfixReady = 1;
                break;

            case 3:
                if (infix[0] == '\0') {
                    printf("Enter an expression first!\n");
                    break;
                }

                infixToPrefix(infix);
                prefixReady = 1;
                break;

            case 4:
                if (!postfixReady) {
                    printf("Convert to postfix first!\n");
                    break;
                }

                printf("Result: %d\n", evaluate(postfix));
                break;

            case 5:
                if (!prefixReady) {
                    printf("Convert to prefix first!\n");
                    break;
                }

                printf("Result: %d\n", prefixEvaluator(prefix));
                break;

            case 6:
                printf("Infix:   %s\n", infix);
                printf("Postfix: %s\n", postfix);
                printf("Prefix:  %s\n", prefix);
                break;

            case 7:
                printf("Exiting...\n");
                return 0;

            default:
                printf("Invalid choice!\n");
        }
    }
}
