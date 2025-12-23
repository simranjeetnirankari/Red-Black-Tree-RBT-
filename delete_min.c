/*******************************************************************************************************************************************************************
*Title          : Delete Minimum
*Description        : This function deletes the minimum data from the given Red Black tree.
*Prototype          : int delete_minimum(tree_t **root);
*Input Parameters   : root – Pointer to the root node of the Red Black tree.
*Output         : Status (SUCCESS / FAILURE)
*******************************************************************************************************************************************************************/
#include "rbt.h"
#include<stdio.h>
#include<stdlib.h>

// Forward declaration for find_minimum and delete (from other files)
extern int find_minimum(tree_t **root, data_t *min);
extern int delete(tree_t **root, data_t item);

int delete_minimum(tree_t **root)
{
    if (*root == NULL) {
        printf("Tree is empty, cannot delete minimum.\n");
        return FAILURE;
    }

    data_t min_data;
    if (find_minimum(root, &min_data) == SUCCESS) {
        printf("Attempting to delete minimum value: %d\n", min_data);
        return delete(root, min_data); // Reuse the general delete function
    } else {
        printf("Failed to find minimum value. (Tree might be empty unexpectedly).\n");
        return FAILURE;
    }
}