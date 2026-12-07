#include "apc.h"

// Divide two positive numbers using repeated subtraction on linked lists
int division(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **res_h, Dlist **res_t)
{
    // Division by zero check
    if (*head2 != NULL && (*head2)->data == 0 && (*head2)->next == NULL)
    {
        printf("Error: Division by zero is not possible\n");
        return FAILURE;
    }

    // If dividend is 0 or dividend < divisor, quotient is 0
    if ((*head1 != NULL && (*head1)->data == 0 && (*head1)->next == NULL) ||
        compare_list(*head1, *head2) < 0)
    {
        if (insert_first(res_h, res_t, 0) == FAILURE)
        {
            return FAILURE;
        }
        return SUCCESS;
    }

    Dlist *rem_h = NULL;
    Dlist *rem_t = NULL;
    Dlist *temp = *head1;
    int started = 0;

    while (temp != NULL)
    {
        // Bring down next digit of dividend into remainder list
        if (insert_last(&rem_h, &rem_t, temp->data) == FAILURE)
        {
            return FAILURE;
        }
        remove_leading_zeros(&rem_h, &rem_t);

        int count = 0;

        // Repeatedly subtract divisor from current remainder
        while (compare_list(rem_h, *head2) >= 0)
        {
            Dlist *new_rem_h = NULL;
            Dlist *new_rem_t = NULL;

            if (subtraction(&rem_h, &rem_t, head2, tail2, &new_rem_h, &new_rem_t) == FAILURE)
            {
                return FAILURE;
            }

            delete_list(&rem_h, &rem_t);
            rem_h = new_rem_h;
            rem_t = new_rem_t;
            count++;
        }

        // Store quotient digit once first non-zero digit is found
        if (count > 0 || started == 1)
        {
            if (insert_last(res_h, res_t, count) == FAILURE)
            {
                return FAILURE;
            }
            started = 1;
        }

        temp = temp->next;
    }

    if (*res_h == NULL)
    {
        if (insert_first(res_h, res_t, 0) == FAILURE)
        {
            return FAILURE;
        }
    }

    delete_list(&rem_h, &rem_t);
    remove_leading_zeros(res_h, res_t);

    return SUCCESS;
}
