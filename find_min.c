/*******************************************************************************************************************************************************************
*Title			: Find Minimum
*Description		: This function finds the minimum data from the given Red Black tree.
*Prototype		: int find_minimum(tree_t **root, data_t *min);
*Input Parameters	: root – Pointer to the root node of the Red Black tree.
			: min – Minimum data present in the tree is collected via this pointer.
*Output			: Status (SUCCESS / FAILURE)
*******************************************************************************************************************************************************************/
#include "rbt.h"
#include<stdio.h>
#include<stdlib.h>
int find_minimum(tree_t **root, data_t *min)
{
	if (*root == NULL) {
		return FAILURE; // Tree is empty
	}

	tree_t *current = *root;
	while (current->left != NULL) {
		current = current->left;
	}

	*min = current->data; // The leftmost node holds the minimum data
	return SUCCESS;
}