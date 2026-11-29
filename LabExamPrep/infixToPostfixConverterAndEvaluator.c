#include <ctype.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#define MAX 20

char stack[MAX];
int top = -1;

char infix[MAX], postfix[MAX];

// Helper functions
// ---------------------------
int isEmpty(void) {
    return top == -1;
}

void push(char operand) {
    if (top == MAX - 1) {
		printf("Stack Overflow\n");
		return;
	}
	stack[++top] = operand;
}

char pop(void) {
    if (top == -1) {
		return '\0';
	} return stack[top--];
}

char peek(void) {
    if (top == -1)
		return '\0';
	return stack[top];
}

int precedence(char operator) {
    switch (operator) {
        case '^': return 3;
        case '*': case '/': return 2;
        case '+': case '-': return 1;
        default: return 0;
    }
}
// ---------------------------

void infixToPostfix(void) {
    top = -1;
    int i = 0, j = 0;
    char ch;

    while ((ch = infix[i]) != '\0') {
        if (isalnum(ch)) {
            postfix[j++] = ch;
        } else if (ch == '(') {
            push(ch);
        } else if (ch == ')') {
            while (!isEmpty() && peek() != '(') {
                postfix[j++] = pop();
            }
            pop();
        } else {
            while (!isEmpty() &&
                ((precedence(peek()) > precedence(ch))
                || (precedence(peek()) == precedence(ch) && ch != '^')) && peek() != '(') {
                postfix[j++] = pop();
            }
            push(ch);
        }
        i++;
    }

    while (!isEmpty()) {
        postfix[j++] = pop();
    } postfix[j++] = '\0';

    printf("Expression converted successfully!\n");
    printf("-----------------------------------------\n");
}

int evaluatePostfix(void) {
    top = -1;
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
                getchar();
                entered[index] = 1;
            }

            push(values[index]);
        }

        else {
            int b = pop();
            int a = pop();

            switch (ch) {
                case '+':
                    push(a+b);
                    break;
                case '-':
                    push(a-b);
                    break;
                case '*':
                    push(a*b);
                    break;
                case '/':
                    push(a/b);
                    break;
                case '^':
                    push((int) pow(a, b));
                    break;
                default:
                    break;
            }
        }
        i++;
    } return pop();
}


int main(void) {
    int choice;

    printf("Infix to Postfix Converter and Evaluator\n");

    while (1) {
        printf("-----------------------------------------\n");
        printf("1. Read Infix Expression\n");
        printf("2. Convert to Postfix Expression\n");
        printf("3. Evaluate Postfix Expression\n");
        printf("4. Exit\n");
        printf("-----------------------------------------\n");
        printf("Enter your choice (1-4): ");
        scanf("%d", &choice);
        printf("-----------------------------------------\n");
        getchar();

        switch (choice) {
            case 1:
                printf("Enter infix expression: ");
                scanf("%19[^\n]", infix);
                getchar();
                break;
            case 2:
                infixToPostfix();
                printf("Postfix expression: %s\n", postfix);
                break;
            case 3:
                printf("Result: %d\n", evaluatePostfix());
                break;
            case 4:
                exit(0);
            default:
                printf("Invalid choice\n");
        }
    }
}
