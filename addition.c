#include "apc.h"

// Add two positive numbers represented as doubly linked lists
int addition(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **res_h, Dlist **res_t)
{
    Dlist *t1 = *tail1;
    Dlist *t2 = *tail2;
    int carry = 0;
    int sum = 0;

    while (t1 != NULL || t2 != NULL)
    {
        sum = carry;

        if (t1 != NULL)
        {
            sum = sum + t1->data;
            t1 = t1->prev;
        }

        if (t2 != NULL)
        {
            sum = sum + t2->data;
            t2 = t2->prev;
        }

        // Check if sum is a 2 digit value
        if (sum > 9)
        {
            carry = 1;
            sum = sum % 10;
        }
        else
        {
            carry = 0;
        }

        if (insert_first(res_h, res_t, sum) == FAILURE)
        {
            return FAILURE;
        }
    }

    // If carry remains at the end, insert at first
    if (carry == 1)
    {
        if (insert_first(res_h, res_t, 1) == FAILURE)
        {
            return FAILURE;
        }
    }

    remove_leading_zeros(res_h, res_t);
    return SUCCESS;
}
