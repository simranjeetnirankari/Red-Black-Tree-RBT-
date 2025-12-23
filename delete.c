/*******************************************************************************************************************************************************************
*Title              : Deletion
*Description        : This function performs deleting of the given data from the given Red Black tree.
*Prototype          : int delete(tree_t **root, data_t item);
*Input Parameters   : root – Pointer to the root node of the Red Black tree.
                    : item – Data to be deleted from the Red Black tree.
*Output             : Status (SUCCESS / FAILURE)
*******************************************************************************************************************************************************************/
#include "rbt.h"   // Changed from apc.h to rbt.h
#include <stdio.h> // For printf
#include <stdlib.h> // For free

// Helper function to find the inorder successor (minimum in a subtree)
static tree_t* tree_minimum(tree_t *node) {
    while (node->left != NULL) {
        node = node->left;
    }
    return node;
}

// Helper function to replace a subtree rooted at u with a subtree rooted at v
// Handles updating parent pointers.
static void transplant(tree_t **root, tree_t *u, tree_t *v) {
    if (u->parent == NULL) { // u is the root
        *root = v;
    } else if (u == u->parent->left) { // u is a left child
        u->parent->left = v;
    } else { // u is a right child
        u->parent->right = v;
    }
    if (v != NULL) { // v's parent becomes u's parent
        v->parent = u->parent;
    }
}

// Helper function for left rotation (copied here for self-containment if delete.c is compiled alone)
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

// Helper function for right rotation (copied here for self-containment if delete.c is compiled alone)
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

// Forward declaration for the balancing function
// Renamed from rb_delete_fixup
static void balance_rbt_after_delete(tree_t **root, tree_t *x);


int delete(tree_t **root, data_t item)
{
    if (*root == NULL) {
        printf("Tree is empty, cannot delete %d.\n", item);
        return FAILURE;
    }

    tree_t *z = *root; // Node to find and delete
    while (z != NULL && z->data != item) {
        if (item < z->data) {
            z = z->left;
        } else {
            z = z->right;
        }
    }

    if (z == NULL) { // Item not found
        printf("Data %d not found in the tree. No deletion.\n", item);
        return FAILURE;
    }

    tree_t *y = z; // y is the node that is actually removed or moved in the tree structure
    tree_t *x;     // x is the child of y that moves into y's original position
    int y_original_color = y->color;

    if (z->left == NULL) { // Case 1: z has no left child (or no children)
        x = z->right;
        transplant(root, z, z->right);
    } else if (z->right == NULL) { // Case 2: z has no right child
        x = z->left;
        transplant(root, z, z->left);
    } else { // Case 3: z has two children
        y = tree_minimum(z->right); // y is z's inorder successor
        y_original_color = y->color;
        x = y->right;

        if (y->parent == z) { // If y is a direct child of z
            if (x != NULL) {
                x->parent = y; // Crucial for balancing if x is not NULL
            }
        } else { // y is not a direct child of z
            transplant(root, y, y->right); // Replace y with its right child
            y->right = z->right;
            if (y->right != NULL) {
                y->right->parent = y;
            }
        }
        transplant(root, z, y); // Replace z with y
        y->left = z->left;
        if (y->left != NULL) {
            y->left->parent = y;
        }
        y->color = z->color; // y takes z's color
    }

    free(z); // Free the node that was logically "deleted"

    if (y_original_color == BLACK) {
        // Only balance if a black node was removed (or replaced by a black node)
        // This causes a double-black violation.
        // x is the node that moved into y's original position.
        balance_rbt_after_delete(root, x);
    }
    printf("Successfully deleted %d.\n", item);
    return SUCCESS;
}

// Helper function to balance Red-Black Tree properties after deletion
// Renamed from rb_delete_fixup
// It assumes NULL children are implicitly black (NIL nodes are not explicitly used).
static void balance_rbt_after_delete(tree_t **root, tree_t *x) {
    while (x != *root && (x == NULL || x->color == BLACK)) {
        if (x == ((x != NULL && x->parent != NULL) ? x->parent->left : NULL)) { // x is a left child (or conceptually was)
            tree_t *w = (x != NULL && x->parent != NULL) ? x->parent->right : NULL; // w is x's sibling

            if (w == NULL) break; // Should not happen in a valid RBT if x->parent->right exists

            if (w->color == RED) { // Case 1: Sibling w is RED
                w->color = BLACK;
                x->parent->color = RED;
                left_rotate(root, x->parent);
                w = x->parent->right; // Sibling w updates after rotation
            }

            if (w == NULL) break; // Re-check w after rotation

            if ((w->left == NULL || w->left->color == BLACK) &&
                (w->right == NULL || w->right->color == BLACK)) { // Case 2: Sibling w is BLACK, both children are BLACK
                w->color = RED;
                x = x->parent; // Move x up
            } else {
                if (w->right == NULL || w->right->color == BLACK) { // Case 3: Sibling w is BLACK, w's right child is BLACK, w's left child is RED
                    if (w->left != NULL) {
                        w->left->color = BLACK;
                    }
                    w->color = RED;
                    right_rotate(root, w);
                    w = x->parent->right; // Sibling w updates after rotation
                }
                // Case 4: Sibling w is BLACK, w's right child is RED
                w->color = x->parent->color;
                x->parent->color = BLACK;
                if (w->right != NULL) {
                    w->right->color = BLACK;
                }
                left_rotate(root, x->parent);
                x = *root; // Terminate loop, done
            }
        } else { // Symmetric cases when x is a right child
            tree_t *w = (x != NULL && x->parent != NULL) ? x->parent->left : NULL; // w is x's sibling

            if (w == NULL) break; // Should not happen

            if (w->color == RED) { // Case 1 (symmetric)
                w->color = BLACK;
                x->parent->color = RED;
                right_rotate(root, x->parent);
                w = x->parent->left;
            }

            if (w == NULL) break;

            if ((w->right == NULL || w->right->color == BLACK) &&
                (w->left == NULL || w->left->color == BLACK)) { // Case 2 (symmetric)
                w->color = RED;
                x = x->parent;
            } else {
                if (w->left == NULL || w->left->color == BLACK) { // Case 3 (symmetric)
                    if (w->right != NULL) {
                        w->right->color = BLACK;
                    }
                    w->color = RED;
                    left_rotate(root, w);
                    w = x->parent->left;
                }
                // Case 4 (symmetric)
                w->color = x->parent->color;
                x->parent->color = BLACK;
                if (w->left != NULL) {
                    w->left->color = BLACK;
                }
                right_rotate(root, x->parent);
                x = *root; // Terminate loop
            }
        }
    }
    if (x != NULL) {
        x->color = BLACK;
    }
}