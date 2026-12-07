#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "binary_tree.h"

int main(void) {
    t_binary_tree tree = NULL;
    char command[2048];

    while (1) {
        char *text;

        if (fgets(command, sizeof(command), stdin) == NULL) {
            break;
        }

        command[strcspn(command, "\n")] = '\0';
        text = command;

        while (isspace((unsigned char)*text)) {
            text++;
        }

        if (strncmp(text, "create", 6) == 0 &&
            (text[6] == '\0' || isspace((unsigned char)text[6]))) {
            int valid;

            text += 6;
            while (isspace((unsigned char)*text)) {
                text++;
            }

            valid = tree_create(&tree, text);

            if (!valid) {
                printf("invalid\n");
            }
        }
        else if (strcmp(text, "pre") == 0) {
            tree_preorder(tree);
            printf("\n");
        }
        else if (strcmp(text, "in") == 0) {
            tree_inorder(tree);
            printf("\n");
        }
        else if (strcmp(text, "post") == 0) {
            tree_postorder(tree);
            printf("\n");
        }
        else if (strncmp(text, "height", 6) == 0 &&
                 isspace((unsigned char)text[6])) {
            char value;
            int found;
            int height;

            if (sscanf(text + 6, " %c", &value) == 1) {
                height = tree_height(tree, value, &found);

                if (found) {
                    printf("%d\n", height);
                } else {
                    printf("invalid\n");
                }
            } else {
                printf("invalid\n");
            }
        }
        else if (strcmp(text, "print") == 0) {
            tree_print(tree);
        }
        else if (strcmp(text, "exit") == 0) {
            break;
        }
        else if (*text != '\0') {
            printf("invalid\n");
        }
    }

    tree_destroy(&tree);
    return 0;
}
