/*******************************************************************************************************************************************************************
*Title          : Insertion
*Description        : This function performs inserting the new data into the given Red Black tree.
*Prototype          : int insert(tree_t **root, data_t item);
*Input Parameters   : root – Pointer to the root node of the Red Black tree.
            : item – New data to be inserted into the Red Black tree.
*Output         : Status (SUCCESS / FAILURE)
*******************************************************************************************************************************************************************/
#include "rbt.h"   
#include <stdlib.h> 
#include <stdio.h> 

// Helper function to perform left rotation
static void left_rotate(tree_t **root, tree_t *x) {
    tree_t *y = x->right;
    x->right = y->left;
    if (y->left != NULL) {
        y->left->parent = x;
    }
    y->parent = x->parent;

    if (x->parent == NULL) {
        *root = y;
    } else if (x == x->parent->left) {
        x->parent->left = y;
    } else {
        x->parent->right = y;
    }
    y->left = x;
    x->parent = y;
}

// Helper function to perform right rotation
static void right_rotate(tree_t **root, tree_t *y) {
    tree_t *x = y->left;
    y->left = x->right;
    if (x->right != NULL) {
        x->right->parent = y;
    }
    x->parent = y->parent;

    if (y->parent == NULL) {
        *root = x;
    } else if (y == y->parent->left) {
        y->parent->left = x;
    } else {
        y->parent->right = x;
    }
    x->right = y;
    y->parent = x;
}

// Helper function to balance Red-Black Tree properties after insertion
// Renamed from insert_fixup
static void balance_rbt_after_insert(tree_t **root, tree_t *z) {
    while (z != *root && z->parent->color == RED) {
        if (z->parent == z->parent->parent->left) { // Parent is left child of grandparent
            tree_t *y = z->parent->parent->right; // Uncle

            if (y != NULL && y->color == RED) { // Case 1: Uncle is RED
                z->parent->color = BLACK;
                y->color = BLACK;
                z->parent->parent->color = RED;
                z = z->parent->parent;
            } else { // Case 2 & 3: Uncle is BLACK (or NULL)
                if (z == z->parent->right) { // Case 2: z is a right child
                    z = z->parent;
                    left_rotate(root, z);
                }
                // Case 3: z is a left child (or was case 2, now z is on the left)
                z->parent->color = BLACK;
                z->parent->parent->color = RED;
                right_rotate(root, z->parent->parent);
            }
        } else { // Parent is right child of grandparent (symmetric cases)
            tree_t *y = z->parent->parent->left; // Uncle

            if (y != NULL && y->color == RED) { // Case 1 (symmetric): Uncle is RED
                z->parent->color = BLACK;
                y->color = BLACK;
                z->parent->parent->color = RED;
                z = z->parent->parent;
            } else { // Case 2 & 3 (symmetric): Uncle is BLACK (or NULL)
                if (z == z->parent->left) { // Case 2 (symmetric): z is a left child
                    z = z->parent;
                    right_rotate(root, z);
                }
                // Case 3 (symmetric): z is a right child (or was case 2, now z is on the right)
                z->parent->color = BLACK;
                z->parent->parent->color = RED;
                left_rotate(root, z->parent->parent);
            }
        }
    }
    (*root)->color = BLACK; // Root must always be BLACK
}


int insert(tree_t **root, data_t item)
{
    tree_t *new_node = (tree_t *)malloc(sizeof(tree_t));
    if (new_node == NULL) {
        perror("Failed to allocate memory for new node");
        return FAILURE;
    }
    new_node->data = item;
    new_node->left = NULL;
    new_node->right = NULL;
    new_node->parent = NULL;
    new_node->color = RED;   // New nodes are always red initially

    tree_t *current = *root;
    tree_t *parent_of_new_node = NULL;

    // Standard BST insertion to find the correct position
    while (current != NULL) {
        parent_of_new_node = current;
        if (item < current->data) {
            current = current->left;
        } else if (item > current->data) {
            current = current->right;
        } else { // Item == current->data (duplicate)
            free(new_node);
            printf("Data %d already exists in the tree. Duplicates not allowed.\n", item);
            return FAILURE;
        }
    }

    new_node->parent = parent_of_new_node;

    // Link the new node into the tree
    if (parent_of_new_node == NULL) {
        *root = new_node;
    } else if (item < parent_of_new_node->data) {
        parent_of_new_node->left = new_node;
    } else {
        parent_of_new_node->right = new_node;
    }

    // Call balancing function to maintain Red-Black Tree properties
    balance_rbt_after_insert(root, new_node);

    printf("Successfully inserted %d.\n", item);
    return SUCCESS;
}