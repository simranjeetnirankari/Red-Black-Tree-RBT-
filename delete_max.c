/*******************************************************************************************************************************************************************
*Title          : Delete Maximum
*Description        : This function deletes the maximum data from the given Red Black tree.
*Prototype          : int delete_maximum(tree_t **root);
*Input Parameters   : root – Pointer to the root node of the Red Black tree.
*Output         : Status (SUCCESS / FAILURE)
*******************************************************************************************************************************************************************/
#include "rbt.h"
#include<stdio.h>
#include<stdlib.h>
// Forward declaration for find_maximum and delete (from other files)
extern int find_maximum(tree_t **root, data_t *max);
extern int delete(tree_t **root, data_t item);

int delete_maximum(tree_t **root)
{
    if (*root == NULL) {
        printf("Tree is empty, cannot delete maximum.\n");
        return FAILURE;
    }

    data_t max_data;
    if (find_maximum(root, &max_data) == SUCCESS) {
        printf("Attempting to delete maximum value: %d\n", max_data);
        return delete(root, max_data); // Reuse the general delete function
    } else {
        printf("Failed to find maximum value. (Tree might be empty unexpectedly).\n");
        return FAILURE;
    }
}