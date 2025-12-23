/**************************************************************************************************************************************************************
*Title		: main function(Driver function)
*Description	: This function is used as the driver function for the all the functions
***************************************************************************************************************************************************************/
#include "rbt.h"
#include <stdio.h>
#include <stdlib.h> 

// Assume print_tree is defined in print_tree.c or similar
// extern void print_tree(tree_t *root); // Already prototyped in rbt.h

int main()
{
	/* Declare the pointers */
	tree_t *root = NULL;
	data_t data;
	data_t minimum;
	data_t maximum;
    int operation; // Declare operation variable
    char option;   // Declare option variable
    int status;    // For capturing function return status

	do
	{
		/* Display the menu */
		printf("\n--- Red Black Tree Operations ---\n");
		printf("1. Insert\n");
        printf("2. Delete\n");
        printf("3. Find Minimum\n");
        printf("4. Delete Minimum\n");
        printf("5. Find Maximum\n");
        printf("6. Delete Maximum\n");
        printf("7. Exit\n"); // Added Exit option

		/* Read the option for performing the operation */
        printf("Enter your choice: ");
        scanf("%d", &operation);

		/* Jump to the option entered by the user */
		switch (operation)
		{
			case 1:
				printf("Enter the data to be inserted into the RB Tree: ");
				scanf("%d", &data);
				status = insert(&root, data); // Capture status
				// The "Note" print is now removed from insert.c if the code is fully updated.
				// So, no need to print an additional message here about its absence.
				if (status == SUCCESS) {
				    // printf("Insertion successful.\n"); // Insert function now prints success directly
				} else {
				    // printf("Insertion failed.\n"); // Insert function now prints failure directly
				}
				print_tree(root);
				break;
			case 2:
				printf("Enter the data to be deleted from the RB Tree: ");
				scanf("%d", &data);
				status = delete(&root, data); // Capture status
				// The "Note" print is now removed from delete.c if the code is fully updated.
				if (status == SUCCESS) {
				    // printf("Deletion successful.\n"); // Delete function now prints success directly
				} else {
				    // printf("Deletion failed or not fully implemented for RBT fixups.\n"); // Delete function now prints failure directly
				}
				print_tree(root);
				break;
			case 3:
				status = find_minimum(&root, &minimum); // Capture status
				if (status == SUCCESS) {
				    printf("Minimum data: %d\n", minimum);
				} else {
				    printf("Tree is empty or failed to find minimum.\n");
				}
				print_tree(root);
				break;
			case 4:
				status = delete_minimum(&root); // Capture status
				if (status == SUCCESS) {
				    // printf("Deletion of minimum successful.\n"); // Min delete prints directly
				} else {
				    // printf("Deletion of minimum failed or not fully implemented for RBT fixups.\n"); // Min delete prints directly
				}
				print_tree(root);
				break;
			case 5:
				status = find_maximum(&root, &maximum); // Capture status
				if (status == SUCCESS) {
				    printf("Maximum data: %d\n", maximum);
				} else {
				    printf("Tree is empty or failed to find maximum.\n");
				}
				print_tree(root);
				break;
			case 6:
				status = delete_maximum(&root); // Capture status
				if (status == SUCCESS) {
				    // printf("Deletion of maximum successful.\n"); // Max delete prints directly
				} else {
				    // printf("Deletion of maximum failed or not fully implemented for RBT fixups.\n"); // Max delete prints directly
				}
				print_tree(root);
				break;
            case 7:
                printf("Exiting...\n");
                return 0; // Exit the program
			default:
				printf("Invalid option. Please try again.\n");
				break;
		}
	// 	printf("Want to continue? Press [yY | nN]: ");
	// 	scanf(" %c", &option); // Added space before %c to consume newline
	// } while (option == 'y' || option == 'Y');
	}while (operation != 7);

	return 0;
}



// Function to print the tree in an in-order traversal
// This will print nodes in ascending order of their data.
void print_tree_inorder(tree_t *node) {
    if (node == NULL) {
        return;
    }

    // Recursively visit the left subtree
    print_tree_inorder(node->left);

    // Print the current node's data (and color if you want to visualize it)
    printf("%d (%s) ", node->data, (node->color == RED) ? "RED" : "BLACK"); // Using RED/BLACK macros

    // Recursively visit the right subtree
    print_tree_inorder(node->right);
}

// The external function declared in rbt.h
void print_tree(tree_t *root) {
    printf("\nRed-Black Tree (In-order traversal): ");
    if (root == NULL) {
        printf("Tree is empty.\n");
        return;
    }
    print_tree_inorder(root);
    printf("\n");
}