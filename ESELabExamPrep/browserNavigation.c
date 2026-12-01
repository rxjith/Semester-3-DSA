#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100

typedef struct Site {
    char url[MAX];
    struct Site* prev;
    struct Site* next;
} Site;

Site *head = NULL, *tail = NULL, *current = NULL;

void enterURLandVisitSite(void);
void back(void);
void forward(void);
void deleteHistoryAndExit(void);

int main(void) {
    int choice;

    printf("Browser Navigation Program:\n");

    while (1) {
        printf("----------------------------\n");
        printf("1. Visit new page\n");
        printf("2. Go back a page\n");
        printf("3. Go forward a page\n");
        printf("4. Exit\n");
        printf("----------------------------\n");
        printf("Enter a choice (1-4): ");
        scanf("%d", &choice);
        printf("----------------------------\n");

        switch (choice) {
            case 1:
                enterURLandVisitSite();
                break;
            case 2:
                back();
                break;
            case 3:
                forward();
                break;
            case 4:
                deleteHistoryAndExit();
            default:
                printf("Invalid choice, please try again!\n");
        }
    }
}

void enterURLandVisitSite(void) {
    char URL[MAX];
    printf("Enter the URL of the site to visit: ");
    scanf(" %[^\n]49s", URL);

    Site *newPage = malloc(sizeof(Site) + strlen(URL) - 1);

    if (!newPage) {
        printf("Memory allocation failed!\n");
        exit(EXIT_FAILURE);
    }

    strcpy(newPage->url, URL);
    newPage->next = NULL;

    if (head == NULL) {
        newPage->prev = NULL;
        head = tail = current = newPage;
    } else {
        tail->next = newPage;
        newPage->prev = tail;
        tail = current = newPage;
    }

    printf("Website visited: %s\n", URL);
}

void back(void) {
    if (current != NULL && current->prev != NULL) {
        current = current->prev;
        printf("Website visited: %s\n", current->url);
    } else {
        printf("Cannot go back a page!\n");
    }
}

void forward(void) {
    if (current != NULL && current->next != NULL) {
        current = current->next;
        printf("Website visited: %s\n", current->url);
    } else {
        printf("Cannot go forward a page!\n");
    }
}

void deleteHistoryAndExit(void) {
    if (head == NULL) {
        printf("Nothing to clear, program complete!\n");
        exit(EXIT_SUCCESS);
    } else {
        Site *temp = tail;
        while (temp != NULL) {
            tail = temp->prev;
            free(temp);
            temp = tail;
        } printf("Browser history erased, program complete!\n");
        exit(EXIT_SUCCESS);
    }
}
