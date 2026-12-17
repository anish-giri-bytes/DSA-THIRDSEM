#include <stdio.h>
#include <stdlib.h>

struct node
{
    int data;
    struct node *next;
};

struct node *head = NULL;

struct node *createNode(int value)
{
    struct node *temp = malloc(sizeof(struct node));
    if (temp == NULL)
    {
        printf("Memory allocation failed\n");
        exit(1);
    }

    temp->data = value;
    temp->next = NULL;
    return temp;
}

void display(void)
{
    struct node *temp = head;

    if (temp == NULL)
        printf("Empty");

    while (temp != NULL)
    {
        printf("%d ", temp->data);
        temp = temp->next;
    }
    printf("\n");
}

void deleteValue(void)
{
    int value;
    struct node *current = head, *previous = NULL;

    printf("Enter value to delete: ");
    if (scanf("%d", &value) != 1)
        return;

    while (current != NULL && current->data != value)
    {
        previous = current;
        current = current->next;
    }

    if (current == NULL)
    {
        printf("Value not found\n");
        return;
    }

    if (previous == NULL)
        head = current->next;
    else
        previous->next = current->next;

    free(current);
}

int main(void)
{
    int n, i, value;
    struct node *temp, *tail = NULL;

    printf("Enter number of nodes: ");
    if (scanf("%d", &n) != 1 || n < 0)
    {
        printf("Invalid number of nodes\n");
        return 1;
    }

    for (i = 1; i <= n; i++)
    {
        printf("Enter element %d: ", i);
        if (scanf("%d", &value) != 1)
        {
            printf("Invalid element\n");
            break;
        }

        temp = createNode(value);
        if (head == NULL)
            head = temp;
        else
            tail->next = temp;
        tail = temp;
    }

    if (i > n)
    {
        printf("Original list: ");
        display();

        deleteValue();
        printf("Updated list: ");
        display();
    }

    while (head != NULL)
    {
        temp = head;
        head = head->next;
        free(temp);
    }

    return 0;
}
