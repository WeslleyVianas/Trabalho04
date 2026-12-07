#ifndef BINARY_TREE_H
#define BINARY_TREE_H

typedef struct node *t_binary_tree;

int tree_create(t_binary_tree *tree, const char *expression);

void tree_preorder(t_binary_tree tree);
void tree_inorder(t_binary_tree tree);
void tree_postorder(t_binary_tree tree);

int tree_height(t_binary_tree tree, char value, int *found);

void tree_print(t_binary_tree tree);
void tree_destroy(t_binary_tree *tree);

#endif
