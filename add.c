#include "apc.h"

int addition(Dlist *head1, Dlist *tail1,
             Dlist *head2, Dlist *tail2,
             Dlist **reshead, Dlist **restail)
{
    Dlist *temp1 = tail1;
    Dlist *temp2 = tail2;

    int sum;
    int carry = 0;

    while (temp1 != NULL || temp2 != NULL || carry != 0)
    {
        sum = carry;

        if (temp1 != NULL)
        {
            sum += temp1->data;
            temp1 = temp1->prev;
        }

        if (temp2 != NULL)
        {
            sum += temp2->data;
            temp2 = temp2->prev;
        }

        carry = sum / 10;
        sum = sum % 10;

        if (insert_at_first(reshead, restail, sum) == FAILURE)
            return FAILURE;
    }

    return SUCCESS;
}