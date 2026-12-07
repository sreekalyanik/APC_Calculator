#include "apc.h"

int multiplication(Dlist *head1, Dlist *tail1,
                   Dlist *head2, Dlist *tail2,
                   Dlist **reshead, Dlist **restail)
{
    int len1;
    int len2;
    int size;

    int *a;
    int *b;
    int *result;

    int i;
    int j;
    int k;
    int value;

    Dlist *temp;

    len1 = list_length(head1);
    len2 = list_length(head2);

    if ((len1 == 1 && head1->data == 0) ||
        (len2 == 1 && head2->data == 0))
    {
        return insert_at_last(reshead, restail, 0);
    }

    a = malloc(len1 * sizeof(int));
    b = malloc(len2 * sizeof(int));

    if (a == NULL || b == NULL)
    {
        free(a);
        free(b);
        return FAILURE;
    }

    temp = head1;
    i = 0;

    while (temp != NULL)
    {
        a[i] = temp->data;
        i++;
        temp = temp->next;
    }

    temp = head2;
    i = 0;

    while (temp != NULL)
    {
        b[i] = temp->data;
        i++;
        temp = temp->next;
    }

    size = len1 + len2;
    result = calloc(size, sizeof(int));

    if (result == NULL)
    {
        free(a);
        free(b);
        return FAILURE;
    }

    for (i = len1 - 1; i >= 0; i--)
    {
        for (j = len2 - 1; j >= 0; j--)
        {
            result[i + j + 1] =
                result[i + j + 1] + (a[i] * b[j]);
        }
    }

    for (k = size - 1; k > 0; k--)
    {
        value = result[k];

        result[k] = value % 10;
        result[k - 1] = result[k - 1] + (value / 10);
    }
    i = 0;

    while (i < size - 1 && result[i] == 0)
    {
        i++;
    }
    while (i < size)
    {
        if (insert_at_last(reshead,
                           restail,
                           result[i]) == FAILURE)
        {
            free(a);
            free(b);
            free(result);

            return FAILURE;
        }

        i++;
    }

    free(a);
    free(b);
    free(result);

    return SUCCESS;
}