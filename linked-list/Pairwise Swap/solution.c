// Swapping Data - O(n) Time and O(1) Space

// 1.Start from the head and initialize curr = head.
// 2.Traverse the list while curr and curr->next are not NULL.
// 3.Swap the data of the current pair (curr->data and curr->next->data).
// 4. Move curr two nodes ahead to process the next pair.
// 5. Stop when fewer than two nodes remain.

#include <stdio.h>
#include <stdlib.h>

struct Node
{
    int data;
    struct Node *next;
};

// Function to swap data of nodes in pairs
struct Node *pairwiseSwap(struct Node *head)
{
    struct Node *curr = head;

    // Traverse the list and swap data in pairs
    while (curr != NULL && curr->next != NULL)
    {

        // Swap data of current node and the next node
        int temp = curr->data;
        curr->data = curr->next->data;
        curr->next->data = temp;

        // Move to the next pair
        curr = curr->next->next;
    }
    return head;
}

void printList(struct Node *head)
{
    struct Node *curr = head;
    while (curr != NULL)
    {
        printf("%d", curr->data);
        if (curr->next)
            printf(" -> ");
        curr = curr->next;
    }
}

struct Node *createNode(int val)
{
    struct Node *newNode = (struct Node *)malloc(sizeof(struct Node));
    newNode->data = val;
    newNode->next = NULL;
    return newNode;
}

int main()
{

    // Creating the linked list:
    // 1 -> 2 -> 3 -> 4 -> 5 -> 6 -> NULL
    struct Node *head = createNode(1);
    head->next = createNode(2);
    head->next->next = createNode(3);
    head->next->next->next = createNode(4);
    head->next->next->next->next = createNode(5);
    head->next->next->next->next->next = createNode(6);

    pairwiseSwap(head);

    printList(head);

    return 0;
}