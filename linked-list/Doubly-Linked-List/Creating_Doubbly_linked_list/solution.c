#include <stdio.h>
#include <stdlib.h>
struct node
{
    int data;
    struct node *next;
    struct node *prev;
};
struct node *Creting_Doubly_linked_list(int no_node)
{
    if (no_node < 1)
    {
        printf("please enter the correct number of no : \n");
        return NULL;
    }
    // else if (no_node == 1)  this is the code can not required !!!.....
    // {
    //     struct node *head = (struct node *)malloc(sizeof(struct node));
    //     if (head == NULL)
    //     {
    //         printf("the Memory Full:-");
    //         return head;
    //     }
    //     else
    //     {
    //         int value;
    //         printf("enter the data: ");
    //         scanf("%d", &value);
    //         head->data = value;
    //         head->next = NULL;
    //         head->prev = NULL;
    //     }
    // }
    else
    {
        struct node *head = NULL;
        struct node *temp = NULL;
        for (int i = 1; i <= no_node; i++)
        {
            struct node *newnode = (struct node *)malloc(sizeof(struct node));

            if (newnode == NULL)
            {
                printf("Memory allocation failed\n");
                return head;
            }
            int data;

            printf("Enter the data in the node %d : ", i);
            scanf("%d", &data);

            newnode->data = data;
            newnode->next = NULL;
            newnode->prev = NULL;
            if (head == NULL)
            {
                head = newnode;
            }
            else
            {
                temp->next = newnode;
                newnode->prev = temp;
            }

            temp = newnode;
        }
        return head;
    }
}
void Traversal_Forward(struct node *head)
{
    struct node *temp = head;

    while (temp != NULL)
    {
        printf("%d ", temp->data);
        temp = temp->next;
    }
}

int main()
{
    int n;

    printf("Enter the number of nodes: ");
    scanf("%d", &n);

    struct node *head = Creting_Doubly_linked_list(n);

    printf("Doubly Linked List: ");
    Traversal_Forward(head);

    return 0;
}
