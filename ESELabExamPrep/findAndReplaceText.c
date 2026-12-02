#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 200

void findAndReplace(char text[], char find[], char replace[], char result[]) {
    int i = 0, j = 0;
    int findlen = strlen(find);

    while (text[i] != '\0') {
        if (findlen > 0 && strncmp(&text[i], find, findlen) == 0) {
            strcpy(&result[j], replace);
            j += strlen(replace);
            i += findlen;
        } else {
            result[j++] = text[i++];
        }
    }

    result[j] = '\0';
}

int main(void) {
    char text[MAX], find[MAX], replace[MAX], result[MAX];

    printf("Enter the original string: ");
    scanf(" %199[^\n]", text);

    printf("Enter string to find: ");
    scanf(" %199[^\n]", find);

    printf("Enter replacement string: ");
    scanf(" %199[^\n]", replace);

    findAndReplace(text, find, replace, result);

    printf("Result: %s\n", result);
}
