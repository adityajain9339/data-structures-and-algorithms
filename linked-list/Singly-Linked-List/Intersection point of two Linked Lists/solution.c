// Intersection point of two Linked Lists
#include <stdio.h>
#include <stdlib.h>

// QUESTION:-
// Given the head of two singly linked lists that merge at some point to form a Y-shaped structure. The two lists may have different lengths and contain distinct nodes initially, but from the intersection point onward, they share the same sequence of nodes. Find the node at which the two linked lists first intersect.

struct node
{
    int data;
    struct node *next;
};

struct node *creatinglinkedlist(int no_node)
{
    struct node *head = NULL;
    struct node *temp = NULL;
    for (int i = 1; i <= no_node; i++)
    {
        int data;
        struct node *newnode = (struct node *)malloc(sizeof(struct node));
        printf("Enter the data in the node %d : ", i);
        scanf("%d", &data);
        if (newnode == NULL)
        {
            printf("Memory allocation failed\n");
            return head;
        }
        newnode->data = data;
        newnode->next = NULL;
        if (head == NULL)
        {
            head = newnode;
        }
        else
        {
            temp->next = newnode;
        }

        temp = newnode;
    }
    return head;
}
struct node* intersectPoint(struct node* head1, struct node* head2) {

    // iterate over second list and for each node
    // Search it in first list
    while (head2 != NULL) {
        struct node* temp = head1;
        while (temp != NULL) {

            // if both nodes are same
            if (temp == head2)
                return head2;
            temp = temp->next;
        }
        head2 = head2->next;
    }

    // intersection is not present between the lists
    return NULL;
}
int main(){
    struct node* head1 = creatinglinkedlist(4);
    struct node* head2 = creatinglinkedlist(5);
    struct node* intersectionPoint = intersectPoint(head1, head2);

    if (intersectionPoint == NULL)
        printf("-1\n");
    else
        printf("%d\n", intersectionPoint->data);

    return 0;

    

}

// Two Nested Loops - O(m × n) Time and O(1) Space
// The idea is to take each node of the first linked list and compare it with every node of the second list. The first common node that appears in both lists will be the intersection point.