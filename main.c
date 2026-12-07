// Name          : Harshitha Bharadwaj V
// Date          : 28-10-2026
// Project Title : Arbitrary Precision Calculator (APC)

#include "apc.h"

int main(int argc, char *argv[])
{
    // Validate command line arguments
    if (cla_validation(argc, argv) == FAILURE)
    {
        return FAILURE;
    }

    Dlist *head1 = NULL;
    Dlist *tail1 = NULL;
    Dlist *head2 = NULL;
    Dlist *tail2 = NULL;
    Dlist *res_h = NULL;
    Dlist *res_t = NULL;

    int sign1 = get_sign(argv[1]);
    int sign2 = get_sign(argv[3]);
    int res_sign = 1;
    char operator = argv[2][0];

    // Convert operand strings into doubly linked lists
    if (digit_to_list(argv[1], &head1, &tail1) == FAILURE)
    {
        printf("Error: Memory allocation failed\n");
        return FAILURE;
    }

    if (digit_to_list(argv[3], &head2, &tail2) == FAILURE)
    {
        printf("Error: Memory allocation failed\n");
        delete_list(&head1, &tail1);
        return FAILURE;
    }

    // Treat -0 as +0
    if (head1->data == 0 && head1->next == NULL)
    {
        sign1 = 1;
    }

    if (head2->data == 0 && head2->next == NULL)
    {
        sign2 = 1;
    }

    int cmp = compare_list(head1, head2);
    int status = SUCCESS;

    switch (operator)
    {
        case '+':
        {
            if (sign1 == sign2)
            {
                status = addition(&head1, &tail1, &head2, &tail2, &res_h, &res_t);
                res_sign = sign1;
            }
            else
            {
                status = subtraction(&head1, &tail1, &head2, &tail2, &res_h, &res_t);
                if (cmp >= 0)
                {
                    res_sign = sign1;
                }
                else
                {
                    res_sign = sign2;
                }
            }
            break;
        }

        case '-':
        {
            if (sign1 != sign2)
            {
                status = addition(&head1, &tail1, &head2, &tail2, &res_h, &res_t);
                res_sign = sign1;
            }
            else
            {
                status = subtraction(&head1, &tail1, &head2, &tail2, &res_h, &res_t);
                if (cmp == 0)
                {
                    res_sign = 1;
                }
                else if (cmp > 0)
                {
                    res_sign = sign1;
                }
                else
                {
                    res_sign = -sign1;
                }
            }
            break;
        }

        case '*':
        case 'x':
        case 'X':
        {
            status = multiplication(&head1, &tail1, &head2, &tail2, &res_h, &res_t);
            if (sign1 == sign2)
            {
                res_sign = 1;
            }
            else
            {
                res_sign = -1;
            }
            break;
        }

        case '/':
        {
            status = division(&head1, &tail1, &head2, &tail2, &res_h, &res_t);
            if (sign1 == sign2)
            {
                res_sign = 1;
            }
            else
            {
                res_sign = -1;
            }
            break;
        }
    }

    if (status == SUCCESS)
    {
        printf("Result = ");

        // Print minus sign only if result is negative and non-zero
        if (res_sign == -1)
        {
            if (!(res_h != NULL && res_h->data == 0 && res_h->next == NULL))
            {
                printf("-");
            }
        }

        print_list(res_h);
    }

    // Free all allocated memory
    delete_list(&head1, &tail1);
    delete_list(&head2, &tail2);
    delete_list(&res_h, &res_t);

    return status;
}
