/***************************************************************************************************************************************************************
*Title          : This the header file for the Red Black Tree
****************************************************************************************************************************************************************/
#ifndef RBT_H
#define RBT_H
#define SUCCESS 0
#define FAILURE -1

// Define colors
#define RED 0
#define BLACK 1

typedef int data_t;

typedef struct node
{
    struct node *left;
    data_t data;
    struct node *right;
    struct node *parent; // <--- This line has been added
    int color;
}tree_t;

/* keep all the prototypes of the functions here */

// Function prototypes (as per provided files)
int insert(tree_t **root, data_t item);
int delete(tree_t **root, data_t item);
int find_minimum(tree_t **root, data_t *min);
int delete_minimum(tree_t **root);
int find_maximum(tree_t **root, data_t *max);
int delete_maximum(tree_t **root);

// Assuming print_tree is external and needs a prototype here for main.c
void print_tree(tree_t *root); // Example prototype, if it exists

#endif