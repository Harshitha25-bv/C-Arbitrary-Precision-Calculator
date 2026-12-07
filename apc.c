#include "apc.h"

// Check whether operand has valid digits and optional sign
int validate_operand(char *str)
{
    int i = 0;

    if (str == NULL)
    {
        return FAILURE;
    }

    // Skip optional + or - sign
    if (str[0] == '+' || str[0] == '-')
    {
        i++;
    }

    // Operand must have at least one digit
    if (str[i] == '\0')
    {
        return FAILURE;
    }

    // Check every character is between '0' and '9'
    while (str[i] != '\0')
    {
        if (str[i] < '0' || str[i] > '9')
        {
            return FAILURE;
        }
        i++;
    }

    return SUCCESS;
}

// Validate command line arguments passed to main
int cla_validation(int argc, char *argv[])
{
    if (argc != 4)
    {
        printf("Error: Invalid number of arguments\n");
        printf("Usage: ./a.out <num1> <operator> <num2>\n");
        return FAILURE;
    }

    if (validate_operand(argv[1]) == FAILURE)
    {
        printf("Error: Invalid first operand\n");
        return FAILURE;
    }

    // Operator must be a single character
    if (argv[2][1] != '\0')
    {
        printf("Error: Invalid operator\n");
        return FAILURE;
    }

    // Check supported operators from class notes
    char op = argv[2][0];
    if (op != '+' &&
        op != '-' &&
        op != '*' &&
        op != 'x' &&
        op != 'X' &&
        op != '/')
    {
        printf("Error: Unsupported operator. Use + - * x X /\n");
        return FAILURE;
    }

    if (validate_operand(argv[3]) == FAILURE)
    {
        printf("Error: Invalid second operand\n");
        return FAILURE;
    }

    return SUCCESS;
}

// Return -1 if negative sign is present, else 1
int get_sign(char *str)
{
    if (str[0] == '-')
    {
        return -1;
    }
    return 1;
}

// Convert input string into doubly linked list using insert_last
int digit_to_list(char *str, Dlist **head, Dlist **tail)
{
    int i = 0;

    if (str[0] == '+' || str[0] == '-')
    {
        i++;
    }

    while (str[i] != '\0')
    {
        if (insert_last(head, tail, str[i] - '0') == FAILURE)
        {
            return FAILURE;
        }
        i++;
    }

    remove_leading_zeros(head, tail);
    return SUCCESS;
}

// Insert node at the beginning of doubly linked list
int insert_first(Dlist **head, Dlist **tail, int data)
{
    Dlist *new = malloc(sizeof(Dlist));

    if (new == NULL)
    {
        return FAILURE;
    }

    new->data = data;
    new->prev = NULL;
    new->next = *head;

    if (*head == NULL)
    {
        *head = new;
        *tail = new;
    }
    else
    {
        (*head)->prev = new;
        *head = new;
    }

    return SUCCESS;
}

// Insert node at the end of doubly linked list
int insert_last(Dlist **head, Dlist **tail, int data)
{
    Dlist *new = malloc(sizeof(Dlist));

    if (new == NULL)
    {
        return FAILURE;
    }

    new->data = data;
    new->next = NULL;
    new->prev = *tail;

    if (*head == NULL)
    {
        *head = new;
        *tail = new;
    }
    else
    {
        (*tail)->next = new;
        *tail = new;
    }

    return SUCCESS;
}

// Delete all nodes in the doubly linked list and free memory
int delete_list(Dlist **head, Dlist **tail)
{
    Dlist *temp;

    while (*head != NULL)
    {
        temp = *head;
        *head = (*head)->next;
        free(temp);
    }

    *tail = NULL;
    return SUCCESS;
}

// Find total number of nodes in the list
int get_length(Dlist *head)
{
    int count = 0;

    while (head != NULL)
    {
        count++;
        head = head->next;
    }

    return count;
}

// Compare two positive linked lists: 1 if list1 > list2, -1 if list1 < list2, 0 if equal
int compare_list(Dlist *head1, Dlist *head2)
{
    int len1 = get_length(head1);
    int len2 = get_length(head2);

    if (len1 > len2)
    {
        return 1;
    }

    if (len1 < len2)
    {
        return -1;
    }

    // If lengths are equal, compare digit by digit from head
    while (head1 != NULL && head2 != NULL)
    {
        if (head1->data > head2->data)
        {
            return 1;
        }

        if (head1->data < head2->data)
        {
            return -1;
        }

        head1 = head1->next;
        head2 = head2->next;
    }

    return 0;
}

// Remove extra leading zeros while keeping one zero if result is 0
void remove_leading_zeros(Dlist **head, Dlist **tail)
{
    Dlist *temp;

    while (*head != NULL && (*head)->data == 0 && (*head)->next != NULL)
    {
        temp = *head;
        *head = (*head)->next;
        (*head)->prev = NULL;
        free(temp);
    }

    if (*head == NULL)
    {
        *tail = NULL;
    }
    else
    {
        temp = *head;
        while (temp->next != NULL)
        {
            temp = temp->next;
        }
        *tail = temp;
    }
}

// Print the digits of the linked list from head to tail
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
