#include "apc.h"

int create_list(char *str, Dlist **head, Dlist **tail)
{
    int i = 0;
    int data;

    if (str == NULL || str[0] == '\0')
        return FAILURE;

    while (str[i] != '\0')
    {
        if (str[i] < '0' || str[i] > '9')
            return FAILURE;

        data = str[i] - '0';

        if (insert_at_last(head, tail, data) == FAILURE)
            return FAILURE;

        i++;
    }

    remove_leading_zeros(head, tail);

    return SUCCESS;
}


int insert_at_first(Dlist **head, Dlist **tail, int data)
{
    Dlist *new = malloc(sizeof(Dlist));

    if (new == NULL)
        return FAILURE;

    new->data = data;
    new->prev = NULL;
    new->next = NULL;

    if (*head == NULL)
    {
        *head = new;
        *tail = new;
    }
    else
    {
        new->next = *head;
        (*head)->prev = new;
        *head = new;
    }

    return SUCCESS;
}


int insert_at_last(Dlist **head, Dlist **tail, int data)
{
    Dlist *new = malloc(sizeof(Dlist));

    if (new == NULL)
        return FAILURE;

    new->data = data;
    new->prev = NULL;
    new->next = NULL;

    if (*head == NULL)
    {
        *head = new;
        *tail = new;
    }
    else
    {
        new->prev = *tail;
        (*tail)->next = new;
        *tail = new;
    }

    return SUCCESS;
}


void delete_list(Dlist **head, Dlist **tail)
{
    Dlist *temp;

    while (*head != NULL)
    {
        temp = *head;
        *head = (*head)->next;
        free(temp);
    }

    *tail = NULL;
}


void print_list(Dlist *head)
{
    if (head == NULL)
    {
        printf("0\n");
        return;
    }

    while (head != NULL)
    {
        printf("%d", head->data);
        head = head->next;
    }

    printf("\n");
}


int list_length(Dlist *head)
{
    int count = 0;

    while (head != NULL)
    {
        count++;
        head = head->next;
    }

    return count;
}


int compare_lists(Dlist *head1, Dlist *head2)
{
    int len1 = list_length(head1);
    int len2 = list_length(head2);

    if (len1 > len2)
        return 1;

    if (len1 < len2)
        return -1;

    while (head1 != NULL)
    {
        if (head1->data > head2->data)
            return 1;

        if (head1->data < head2->data)
            return -1;

        head1 = head1->next;
        head2 = head2->next;
    }

    return 0;
}


void remove_leading_zeros(Dlist **head, Dlist **tail)
{
    Dlist *temp;

    while (*head != NULL &&
           (*head)->data == 0 &&
           (*head)->next != NULL)
    {
        temp = *head;
        *head = (*head)->next;
        (*head)->prev = NULL;
        free(temp);
    }

    if (*head == NULL)
        *tail = NULL;
}