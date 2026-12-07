#ifndef APC_H
#define APC_H

#include <stdio.h>
#include <stdlib.h>

#define SUCCESS 0
#define FAILURE -1

// Doubly linked list node structure
typedef struct node
{
    struct node *prev;
    int data;
    struct node *next;
} Dlist;

// Validation and string conversion functions
int cla_validation(int argc, char *argv[]);
int validate_operand(char *str);
int get_sign(char *str);
int digit_to_list(char *str, Dlist **head, Dlist **tail);

// Doubly linked list basic operations
int insert_first(Dlist **head, Dlist **tail, int data);
int insert_last(Dlist **head, Dlist **tail, int data);
int delete_list(Dlist **head, Dlist **tail);
int get_length(Dlist *head);
int compare_list(Dlist *head1, Dlist *head2);
void remove_leading_zeros(Dlist **head, Dlist **tail);
void print_list(Dlist *head);

// Arithmetic operation functions
int addition(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **res_h, Dlist **res_t);
int subtraction(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **res_h, Dlist **res_t);
int multiplication(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **res_h, Dlist **res_t);
int division(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **res_h, Dlist **res_t);

#endif
