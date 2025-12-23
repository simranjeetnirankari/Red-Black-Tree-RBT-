/*******************************************************************************************************************************************************************
*Title			: Find Maximum
*Description		: This function finds the maximum data from the given Red Black tree.
*Prototype		: int find_maximum(tree_t **root, data_t *max);
*Input Parameters	: root – Pointer to the root node of the Red Black tree.
			: max – Maximum data present in the tree is collected via this pointer.
*Output			: Status (SUCCESS / FAILURE)
*******************************************************************************************************************************************************************/
#include "rbt.h" 
#include<stdio.h>
#include<stdlib.h>
int find_maximum(tree_t **root, data_t *max)
{
	if (*root == NULL) {
		return FAILURE; // Tree is empty
	}

	tree_t *current = *root;
	while (current->right != NULL) {
		current = current->right;
	}

	*max = current->data; // The rightmost node holds the maximum data
	return SUCCESS;
}