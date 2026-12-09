#include "header.h"
Status validate_number(char *str)
{
    int i = 0;

    if (str[0] == '\0')
        return FAILURE;

    // Sign only at beginning
    if (str[0] == '+' || str[0] == '-')
        i++;

    // Sign alone is invalid
    if (str[i] == '\0')
        return FAILURE;

    // Remaining characters must be digits
    for (; str[i] != '\0'; i++)
    {
        if (str[i] < '0' || str[i] > '9')
            return FAILURE;
    }

    return SUCCESS;
}
Status validate_operator(char *str)
{
    if (strlen(str) != 1)
        return FAILURE;

    if (str[0] == '+' || str[0] == '-' ||
        str[0] == '*' || str[0] == 'X' ||
        str[0] == 'x' || str[0] == '/')
        return SUCCESS;

    return FAILURE;
}

Status validate_cla(int argc, char *argv[])
{
    if (argc != 4)
    {
        printf("Error: Invalid number of arguments\n");
        return FAILURE;
    }

    if (validate_number(argv[1]) == FAILURE)
    {
        printf("Error: Invalid first operand\n");
        return FAILURE;
    }

    if (validate_operator(argv[2]) == FAILURE)
    {
        printf("Error: Invalid operator\n");
        return FAILURE;
    }

    if (validate_number(argv[3]) == FAILURE)
    {
        printf("Error: Invalid second operand\n");
        return FAILURE;
    }

    return SUCCESS;
}

void insert_last(Node **head, Node **tail, int data)
{
    Node *new = malloc(sizeof(Node));

    if (new == NULL)
        return;

    new->data = data;
    new->prev = *tail;
    new->next = NULL;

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
}

void insert_first(Node **head, Node **tail, int data)
{
    Node *new = malloc(sizeof(Node));

    if (new == NULL)
        return;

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
}

void store_number(char *str, Node **head, Node **tail)
{
    int i = 0;

    // Skip sign
    if (str[i] == '+' || str[i] == '-')
        i++;

    // Skip leading zeros
    while (str[i] == '0' && str[i + 1] != '\0')
        i++;

    // Store digits
    while (str[i] != '\0')
    {
        insert_last(head, tail, str[i] - '0');
        i++;
    }
}
int compare(Node *head1, Node *head2)
{
    Node *t1 = head1;
    Node *t2 = head2;

    int c1 = 0, c2 = 0;

    while (t1 != NULL)
    {
        c1++;
        t1 = t1->next;
    }

    while (t2 != NULL)
    {
        c2++;
        t2 = t2->next;
    }

    if (c1 > c2)
        return 1;

    if (c1 < c2)
        return -1;

    t1 = head1;
    t2 = head2;

    while (t1 != NULL)
    {
        if (t1->data > t2->data)
            return 1;

        if (t1->data < t2->data)
            return -1;

        t1 = t1->next;
        t2 = t2->next;
    }

    return 0;
}

void print_list(Node *head)
{
    // Remove leading zeros
    while (head->data == 0 && head->next != NULL)
    {
        Node *temp = head;
        head = head->next;
        free(temp);
    }

    while (head != NULL)
    {
        printf("%d", head->data);
        head = head->next;
    }

    printf("\n");
}

void free_list(Node **head, Node **tail)
{
    while (*head != NULL)
    {
        Node *temp = *head;

        *head = (*head)->next;

        if (*head == NULL)
            *tail = NULL;
        else
            (*head)->prev = NULL;

        free(temp);
    }
}
