#include "apc.h"

// Subtract two positive numbers represented as doubly linked lists
int subtraction(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **res_h, Dlist **res_t)
{
    int cmp = compare_list(*head1, *head2);

    // If both numbers are equal, result is 0
    if (cmp == 0)
    {
        if (insert_first(res_h, res_t, 0) == FAILURE)
        {
            return FAILURE;
        }
        return SUCCESS;
    }

    Dlist *t1 = *tail1;
    Dlist *t2 = *tail2;

    // Always perform larger number minus smaller number
    if (cmp < 0)
    {
        t1 = *tail2;
        t2 = *tail1;
    }

    int borrow = 0;
    int num1 = 0;
    int num2 = 0;
    int diff = 0;

    while (t1 != NULL || t2 != NULL)
    {
        num1 = 0;
        num2 = 0;

        if (t1 != NULL)
        {
            num1 = t1->data;
            t1 = t1->prev;
        }

        if (t2 != NULL)
        {
            num2 = t2->data;
            t2 = t2->prev;
        }

        diff = num1 - borrow - num2;

        // Borrow 10 from previous node if diff is negative
        if (diff < 0)
        {
            diff = diff + 10;
            borrow = 1;
        }
        else
        {
            borrow = 0;
        }

        if (insert_first(res_h, res_t, diff) == FAILURE)
        {
            return FAILURE;
        }
    }

    remove_leading_zeros(res_h, res_t);
    return SUCCESS;
}
