#ifndef HEADER_H
#define HEADER_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef enum
{
    SUCCESS,
    FAILURE
} Status;

typedef struct node
{
    int data;
    struct node *prev;
    struct node *next;
} Node;

Status validate_number(char *str);
Status validate_operator(char *str);
Status validate_cla(int argc, char *argv[]);

void insert_last(Node **head, Node **tail, int data);
void insert_first(Node **head, Node **tail, int data);

void store_number(char *str, Node **head, Node **tail);
int compare(Node *head1, Node *head2);

void addition(Node *tail1, Node *tail2,
              Node **head_res, Node **tail_res);

void subtraction(Node *head1, Node *head2,
                 Node **head_res, Node **tail_res);

void multiplication(Node *head1, Node *head2,
                    Node **head_res, Node **tail_res);
void division(Node *head1, Node *head2,
              Node **head_res, Node **tail_res);

void print_list(Node *head);
void free_list(Node **head, Node **tail);


#endif
