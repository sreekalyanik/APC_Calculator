#include "apc.h"

int division(Dlist *head1, Dlist *tail1,
             Dlist *head2, Dlist *tail2,
             Dlist **reshead, Dlist **restail)
{
    Dlist *remainder_head = NULL;
    Dlist *remainder_tail = NULL;
    Dlist *temp;
    Dlist *sub_head;
    Dlist *sub_tail;

    int cmp;
    int quotient_digit;
    if (head2->data == 0 && head2->next == NULL)
    {
        printf("ERROR: Division by zero\n");
        return FAILURE;
    }
    cmp = compare_lists(head1, head2);

    if (cmp < 0)
    {
        return insert_at_last(reshead, restail, 0);
    }
    if (cmp == 0)
    {
        return insert_at_last(reshead, restail, 1);
    }
    temp = head1;
    while (temp != NULL)
    {
        if (insert_at_last(&remainder_head,
                           &remainder_tail,
                           temp->data) == FAILURE)
        {
            delete_list(&remainder_head, &remainder_tail);
            return FAILURE;
        }
        remove_leading_zeros(&remainder_head,
                             &remainder_tail);
        quotient_digit = 0;

        while (compare_lists(remainder_head, head2) >= 0)
        {
            sub_head = NULL;
            sub_tail = NULL;

            if (subtraction(remainder_head,
                            remainder_tail,
                            head2,
                            tail2,
                            &sub_head,
                            &sub_tail) == FAILURE)
            {
                delete_list(&remainder_head,
                            &remainder_tail);
                return FAILURE;
            }

            delete_list(&remainder_head,
                        &remainder_tail);

            remainder_head = sub_head;
            remainder_tail = sub_tail;

            quotient_digit++;
        }

        if (insert_at_last(reshead,
                           restail,
                           quotient_digit) == FAILURE)
        {
            delete_list(&remainder_head,
                        &remainder_tail);
            return FAILURE;
        }
        temp = temp->next;
    }
    remove_leading_zeros(reshead, restail);
    delete_list(&remainder_head, &remainder_tail);
    return SUCCESS;
}