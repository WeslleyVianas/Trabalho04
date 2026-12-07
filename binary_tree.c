#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include "binary_tree.h"

struct node {
    char value;
    t_binary_tree left;
    t_binary_tree right;
};

static void skip_spaces(const char **text) {
    while (isspace((unsigned char)**text)) {
        (*text)++;
    }
}

static void destroy_node(t_binary_tree tree) {
    if (tree == NULL) {
        return;
    }

    destroy_node(tree->left);
    destroy_node(tree->right);
    free(tree);
}

static t_binary_tree read_subtree(const char **text, int *valid) {
    t_binary_tree tree;
    char value;

    skip_spaces(text);

    if (**text != '(') {
        *valid = 0;
        return NULL;
    }

    (*text)++;
    skip_spaces(text);

    if (**text == ')') {
        (*text)++;
        return NULL;
    }

    value = **text;

    if (value == '\0' || value == ',' || value == '(' || value == ')' ||
        isspace((unsigned char)value)) {
        *valid = 0;
        return NULL;
    }

    (*text)++;
    skip_spaces(text);

    if (**text != ',') {
        *valid = 0;
        return NULL;
    }
    (*text)++;

    tree = malloc(sizeof(struct node));
    if (tree == NULL) {
        *valid = 0;
        return NULL;
    }

    tree->value = value;
    tree->left = NULL;
    tree->right = NULL;

    tree->left = read_subtree(text, valid);
    if (!*valid) {
        destroy_node(tree);
        return NULL;
    }

    skip_spaces(text);
    if (**text != ',') {
        *valid = 0;
        destroy_node(tree);
        return NULL;
    }
    (*text)++;

    tree->right = read_subtree(text, valid);
    if (!*valid) {
        destroy_node(tree);
        return NULL;
    }

    skip_spaces(text);
    if (**text != ')') {
        *valid = 0;
        destroy_node(tree);
        return NULL;
    }
    (*text)++;

    return tree;
}

int tree_create(t_binary_tree *tree, const char *expression) {
    const char *text = expression;
    t_binary_tree new_tree;
    int valid = 1;

    new_tree = read_subtree(&text, &valid);
    skip_spaces(&text);

    if (!valid || new_tree == NULL || *text != '\0') {
        destroy_node(new_tree);
        return 0;
    }

    tree_destroy(tree);
    *tree = new_tree;
    return 1;
}

void tree_preorder(t_binary_tree tree) {
    if (tree == NULL) {
        return;
    }

    printf("%c ", tree->value);
    tree_preorder(tree->left);
    tree_preorder(tree->right);
}

void tree_inorder(t_binary_tree tree) {
    if (tree == NULL) {
        return;
    }

    tree_inorder(tree->left);
    printf("%c ", tree->value);
    tree_inorder(tree->right);
}

void tree_postorder(t_binary_tree tree) {
    if (tree == NULL) {
        return;
    }

    tree_postorder(tree->left);
    tree_postorder(tree->right);
    printf("%c ", tree->value);
}

static int node_height(t_binary_tree tree);

static int find_height(t_binary_tree tree, char value, int *found) {
    int left_height;
    int right_height;

    if (tree == NULL) {
        return -1;
    }

    if (tree->value == value) {
        *found = 1;
        return node_height(tree);
    }

    left_height = find_height(tree->left, value, found);
    if (*found) {
        return left_height;
    }

    right_height = find_height(tree->right, value, found);
    return right_height;
}

int tree_height(t_binary_tree tree, char value, int *found) {
    *found = 0;
    return find_height(tree, value, found);
}

static int node_height(t_binary_tree tree) {
    int left_height;
    int right_height;

    if (tree == NULL) {
        return -1;
    }

    left_height = node_height(tree->left);
    right_height = node_height(tree->right);

    if (left_height > right_height) {
        return left_height + 1;
    }

    return right_height + 1;
}

static void print_sideways(t_binary_tree tree, int level) {
    int i;

    if (tree == NULL) {
        return;
    }

    print_sideways(tree->right, level + 1);

    for (i = 0; i < level; i++) {
        printf("    ");
    }
    printf("%c\n", tree->value);

    print_sideways(tree->left, level + 1);
}

void tree_print(t_binary_tree tree) {
    print_sideways(tree, 0);
}

void tree_destroy(t_binary_tree *tree) {
    if (tree == NULL) {
        return;
    }

    destroy_node(*tree);
    *tree = NULL;
}
