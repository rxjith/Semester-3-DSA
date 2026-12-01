#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 50

typedef struct Node {
    char data;
    struct Node *left;
    struct Node *right;
} Node;

char stack[MAX];
int top = -1;

char infix[MAX], postfix[MAX];
Node *root = NULL;

void push(char ch) {
    if (top == MAX - 1) {
        printf("Stack overflow!\n");
        return;
    } stack[++top] = ch;
}

char pop(void) {
    if (top == -1) {
        printf("Stack underflow!\n");
        return '\0';
    } return stack[top--];
}

char peek(void) {
    if (top == -1) {
        printf("Stack underflow!\n");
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

Node* treeStack[MAX];
int treeTop = -1;

void pushTree(Node* ptr) {
    if (treeTop == MAX - 1) {
        printf("Tree stack overflow!\n");
        return;
    } treeStack[++treeTop] = ptr;
}

Node* popTree(void) {
    if (treeTop == -1) {
        printf("Tree stack underflow!\n");
        return NULL;
    } return treeStack[treeTop--];
}

void readInfix(void) {
    printf("Enter infix expression: "); scanf(" %49[^\n]", infix);
    printf("--------------------------------\n");
    printf("Infix expression: %s\n", infix);
    return;
}

void display(char exp[]) {
    int i = 0; char ch;
    while ((ch = exp[i]) != '\0') {
        printf("%c", ch);
        i++;
    } printf("\n");
}

void convertInfixToPostfix() {
    if (!strcmp(infix, "")) {
        readInfix();
    }

    top = -1;
    int i = 0, j = 0; char ch;

    while ((ch = infix[i]) != '\0') {
        if (isalnum(ch)) postfix[j++] = ch;
        else if (ch == '(') push(ch);
        else if (ch == ')') {
            while (!isEmpty() && peek() != '(') {
                postfix[j++] = pop();
            } pop();
        } else {
            while (!isEmpty() && peek() != '(' &&
                   (precedence(peek()) > precedence(ch) ||
                   (precedence(peek()) == precedence(ch) && ch != '^'))) {
                postfix[j++] = pop();
            } push(ch);
        } i++;
    }

    while (!isEmpty()) {
        postfix[j++] = pop();
    } postfix[j] = '\0';

    printf("Expression converted successfully!\n");
}

void buildExpressionTree(void) {
    treeTop = -1;
    int i = 0; char ch;

    while ((ch = postfix[i]) != '\0') {
        Node *newNode = malloc(sizeof(Node));

        if (newNode == NULL) {
            printf("Memory allocation failed!\n");
            exit(EXIT_FAILURE);
        }

        newNode->data = ch;
        newNode->left = newNode->right = NULL;

        if (isalnum(ch)) {
            pushTree(newNode);
        } else {
            newNode->right = popTree();
            newNode->left = popTree();
            pushTree(newNode);
        } i++;
    } root = popTree();
}

void preOrder(Node* ptr) {
    if (ptr != NULL) {
        printf("%c", ptr->data);
        preOrder(ptr->left);
        preOrder(ptr->right);
    }
}

void postOrder(Node* ptr) {
    if (ptr != NULL) {
        postOrder(ptr->left);
        postOrder(ptr->right);
        printf("%c", ptr->data);
    }
}

void freeTree(Node* ptr) {
    if (ptr != NULL) {
        freeTree(ptr->left);
        freeTree(ptr->right);
        free(ptr);
    }
}

int main(void) {
    int choice;

    printf("Building Expression Tree from Infix Expression Tree + Traversals Program:\n");

    while (1) {
        printf("----------------------------------\n");
        printf("1. Read Infix Expression\n");
        printf("2. Convert to Expression Tree\n");
        printf("3. Display Prefix Expression (Pre-order traversal)\n");
        printf("4. Display Postfix Expression (Post-order traversal)\n");
        printf("5. Exit\n");
        printf("----------------------------------\n");
        printf("Enter your choice (1-5): "); scanf("%d", &choice);
        printf("----------------------------------\n");

        switch (choice) {
            case 1:
                readInfix();
                break;
            case 2:
                convertInfixToPostfix();
                freeTree(root);
                root = NULL;
                buildExpressionTree();
                printf("Expression tree built successfully!\n");
                break;
            case 3:
                if (root == NULL) {
                    printf("Expression tree was not built. Please run option 2 first!\n");
                    break;
                }
                printf("Prefix Expression: "); preOrder(root); printf("\n");
                break;
            case 4:
                if (root == NULL) {
                    printf("Expression tree was not built. Please run option 2 first!\n");
                    break;
                }
                printf("Postfix Expression: "); postOrder(root); printf("\n");
                break;
            case 5:
                if (root != NULL) {
                    freeTree(root);
                    root = NULL;
                    printf("Expression tree's nodes were freed successfully!\n");
                }
                printf("Program complete!\n");
                printf("----------------------------------\n");
                exit(EXIT_SUCCESS);
            default:
                printf("Invalid choice, please try again!\n");
        }
    }
}
