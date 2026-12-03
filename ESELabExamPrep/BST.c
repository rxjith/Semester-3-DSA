#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node *left;
    struct Node *right;
} Node;

Node *root = NULL;

Node* createNode(int val);
Node* insert(Node* root, int val);
void inOrder(Node* root);
void preOrder(Node* root);
void postOrder(Node* root);
int search(Node* root, int val);
Node* findMin(Node* root);
int height(Node* root);
Node* deleteNode(Node* root, int val);
void freeBST(Node* root);

int main(void) {
    int choice, val;

    printf("Binary Search Tree Program:\n");

    while (1) {
        printf("-----------------------------\n");
        printf("1. Insert a node\n");
        printf("2. Display (in-order)\n");
        printf("3. Display (pre-order)\n");
        printf("4. Display (post-order)\n");
        printf("5. Search for a node\n");
        printf("6. Height of the BST\n");
        printf("7. Delete a node\n");
        printf("8. Exit\n");
        printf("-----------------------------\n");
        printf("Enter your choice (1-8): ");
        scanf("%d", &choice);
        printf("-----------------------------\n");

        switch (choice) {
            case 1:
                printf("Enter a value to insert: ");
                scanf("%d", &val);
                root = insert(root, val);
                printf("%d inserted!\n", val);
                break;

            case 2:
                printf("BST Contents (in-order): ");
                inOrder(root);
                printf("\n");
                break;

            case 3:
                printf("BST Contents (pre-order): ");
                preOrder(root);
                printf("\n");
                break;

            case 4:
                printf("BST Contents (post-order): ");
                postOrder(root);
                printf("\n");
                break;

            case 5:
                printf("Enter value of node to search for: ");
                scanf("%d", &val);
                int isFound = search(root, val);
                isFound ? printf("%d found!\n", val) : printf("%d was NOT found!\n", val);
                break;

            case 6:
                printf("Height of Binary Search Tree: %d\n", height(root));
                break;

            case 7:
                printf("Enter value of node to delete: ");
                scanf("%d", &val);
                if (search(root, val)) {
                    root = deleteNode(root, val);
                    printf("%d was deleted!\n", val);
                } else {
                    printf("%d was NOT found in the BST!\n", val);
                }
                break;

            case 8:
                freeBST(root);
                root = NULL;
                printf("BST nodes were freed!\n");
                printf("Program completed!\n");
                printf("-----------------------------\n");
                exit(EXIT_SUCCESS);

            default:
                printf("Invalid choice, please try again!\n");
        }
    }
}

Node* createNode(int val) {
    Node *newNode = malloc(sizeof(Node));

    if (!newNode) {
        printf("Memory allocation failed!\n");
        exit(EXIT_FAILURE);
    }

    newNode->data = val;
    newNode->left = newNode->right = NULL;
    return newNode;
}

Node* insert(Node* root, int val) {
    if (root == NULL) {
        return createNode(val);
    }

    if (val < root->data) root->left = insert(root->left, val);
    else if (val > root->data) root->right = insert(root->right, val);

    return root;
}

void inOrder(Node* root) {
    if (root == NULL) return;
    inOrder(root->left);
    printf("%d ", root->data);
    inOrder(root->right);
}

void preOrder(Node* root) {
    if (root == NULL) return;
    printf("%d ", root->data);
    preOrder(root->left);
    preOrder(root->right);
}

void postOrder(Node* root) {
    if (root == NULL) return;
    postOrder(root->left);
    postOrder(root->right);
    printf("%d ", root->data);
}

int search(Node* root, int val) {
    if (root == NULL) return 0;
    if (root->data == val) return 1;
    return (val < root->data) ? search(root->left, val) : search(root->right, val);
}

Node* findMin(Node* root) {
    if (root == NULL) return root;
    if (root->left == NULL) return root;
    return findMin(root->left);
}

int height(Node* root) {
    if (root == NULL) return 0;

    int leftH = height(root->left);
    int rightH = height(root->right);

    return 1 + (leftH > rightH ? leftH : rightH);
}

Node* deleteNode(Node* root, int val) {
    if (root == NULL) return root;

    if (val < root->data) root->left = deleteNode(root->left, val);
    else if (val > root->data) root->right = deleteNode(root->right, val);
    else {
        if (root->left == NULL) {
            Node *temp = root->right;
            free(root);
            return temp;
        } else if (root->right == NULL) {
            Node *temp = root->left;
            free(root);
            return temp;
        }

        Node* temp = findMin(root->right);
        root->data = temp->data;
        root->right = deleteNode(root->right, temp->data);
    }

    return root;
}

void freeBST(Node* root) {
    if (root == NULL) return;
    freeBST(root->left);
    freeBST(root->right);
    free(root);
}
