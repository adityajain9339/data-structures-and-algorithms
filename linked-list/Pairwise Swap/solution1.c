// [Expected Approach] - Changing Links - O(n) Time and O(1) Space

// 1. Handle the cases where the list has fewer than two nodes.
// 2. Initialize prev and curr to the first and second nodes of the current pair, and update head to curr.
// 3. For each pair, store the starting node of the next pair before modifying any links.
// 4. Reverse the link between the current pair by making curr->next point to prev.
// 5.If no more pairs remain (or only one node is left), connect the remaining node and stop.
// 6.Otherwise, connect the current swapped pair to the next swapped pair.
// 7.Move prev and curr to the next pair and repeat until all pairs are processed.


#include <stdio.h>
#include <stdlib.h>

// A linked list node
struct Node {
    int data;
    struct Node* next;
};

// Function to create a new node
struct Node* newNode(int x) {
    struct Node* temp = (struct Node*)malloc(sizeof(struct Node));

    temp->data = x;
    temp->next = NULL;

    return temp;
}

// Function to pairwise swap nodes
struct Node* pairwiseSwap(struct Node* head) {

    // Handle base cases
    if (head == NULL || head->next == NULL)
        return head;

    // Initialize pointers
    struct Node* prev = head;
    struct Node* curr = head->next;

    // Update head to second node
    head = curr;

    // Traverse list in pairs
    while (1) {

        // Store next pair starting node
        struct Node* next = curr->next;

        // Perform swap
        curr->next = prev;

        // Check remaining nodes
        if (next == NULL || next->next == NULL) {

            prev->next = next;
            break;
        }

        // Connect current pair to next pair
        prev->next = next->next;

        // Move to next pair
        prev = next;
        curr = prev->next;
    }

    return head;
}

// Function to print linked list
void printList(struct Node* node) {

    while (node != NULL) {

        printf("%d", node->data);

        if (node->next != NULL)
            printf(" -> ");

        node = node->next;
    }

    printf("\n");
}

// Main function
int main() {

    struct Node* head = newNode(1);

    head->next = newNode(2);
    head->next->next = newNode(3);
    head->next->next->next = newNode(4);
    head->next->next->next->next = newNode(5);

    // Pairwise swap
    head = pairwiseSwap(head);

    // Print result
    printList(head);

    return 0;
}
