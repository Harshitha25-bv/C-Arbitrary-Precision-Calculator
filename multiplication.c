#include "apc.h"

// Multiply two positive numbers using partial product lists
int multiplication(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **res_h, Dlist **res_t)
{
    // If either number is 0, final result is 0
    if (((*head1)->data == 0 && (*head1)->next == NULL) ||
        ((*head2)->data == 0 && (*head2)->next == NULL))
    {
        if (insert_first(res_h, res_t, 0) == FAILURE)
        {
            return FAILURE;
        }
        return SUCCESS;
    }

    Dlist *t2 = *tail2;
    Dlist *temp_res2_h = NULL;
    Dlist *temp_res2_t = NULL;
    int zero_count = 0;

    while (t2 != NULL)
    {
        Dlist *t1 = *tail1;
        Dlist *temp_res1_h = NULL;
        Dlist *temp_res1_t = NULL;
        int carry = 0;
        int prod = 0;

        // Multiply each digit of num1 with current digit of num2
        while (t1 != NULL)
        {
            prod = (t1->data * t2->data) + carry;
            carry = prod / 10;

            if (insert_first(&temp_res1_h, &temp_res1_t, prod % 10) == FAILURE)
            {
                return FAILURE;
            }

            t1 = t1->prev;
        }

        // Insert remaining carry digit
        if (carry > 0)
        {
            if (insert_first(&temp_res1_h, &temp_res1_t, carry) == FAILURE)
            {
                return FAILURE;
            }
        }

        // Append trailing zeros for place value shift
        for (int i = 0; i < zero_count; i++)
        {
            if (insert_last(&temp_res1_h, &temp_res1_t, 0) == FAILURE)
            {
                return FAILURE;
            }
        }

        // Store first partial product directly into temp_res2
        if (temp_res2_h == NULL)
        {
            temp_res2_h = temp_res1_h;
            temp_res2_t = temp_res1_t;
        }
        else
        {
            Dlist *final_h = NULL;
            Dlist *final_t = NULL;

            if (addition(&temp_res2_h, &temp_res2_t, &temp_res1_h, &temp_res1_t, &final_h, &final_t) == FAILURE)
            {
                return FAILURE;
            }

            // Free temp_res1 and old temp_res2 as explained in class
            delete_list(&temp_res1_h, &temp_res1_t);
            delete_list(&temp_res2_h, &temp_res2_t);

            temp_res2_h = final_h;
            temp_res2_t = final_t;
        }

        zero_count++;
        t2 = t2->prev;
    }

    *res_h = temp_res2_h;
    *res_t = temp_res2_t;
    remove_leading_zeros(res_h, res_t);

    return SUCCESS;
}
