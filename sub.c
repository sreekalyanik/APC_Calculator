#include "apc.h"

int subtraction(Dlist *head1, Dlist *tail1,
                Dlist *head2, Dlist *tail2,
                Dlist **reshead, Dlist **restail)
{
    Dlist *temp1;
    Dlist *temp2;

    int borrow = 0;
    int diff;
    int cmp;

    cmp = compare_lists(head1, head2);

    if (cmp == 0)
    {
        return insert_at_last(reshead, restail, 0);
    }

    if (cmp > 0)
    {
        temp1 = tail1;
        temp2 = tail2;
    }
    else
    {
        temp1 = tail2;
        temp2 = tail1;
    }

    while (temp1 != NULL)
    {
        diff = temp1->data - borrow;

        if (temp2 != NULL)
        {
            diff = diff - temp2->data;
            temp2 = temp2->prev;
        }

        if (diff < 0)
        {
            diff += 10;
            borrow = 1;
        }
        else
        {
            borrow = 0;
        }

        if (insert_at_first(reshead, restail, diff) == FAILURE)
            return FAILURE;

        temp1 = temp1->prev;
    }

    remove_leading_zeros(reshead, restail);

    return SUCCESS;
}