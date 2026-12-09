#include "header.h"

static int cmp_div(Node *head1, Node *head2)
{
    Node *t1 = head1, *t2 = head2;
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

static void subtract_div(Node **head1, Node **tail1, Node *head2)
{
    Node *t1 = *tail1, *t2 = head2;
    Node *tail2 = head2;
    int sub, borrow = 0;

    while (tail2->next != NULL)
        tail2 = tail2->next;

    t2 = tail2;

    while (t1 != NULL)
    {
        sub = t1->data - borrow;

        if (t2 != NULL)
        {
            sub -= t2->data;
            t2 = t2->prev;
        }

        if (sub < 0)
        {
            sub += 10;
            borrow = 1;
        }
        else
        {
            borrow = 0;
        }

        t1->data = sub;
        t1 = t1->prev;
    }

    while ((*head1)->data == 0 && (*head1)->next != NULL)
    {
        Node *temp = *head1;
        *head1 = temp->next;
        (*head1)->prev = NULL;
        free(temp);
    }
}

void division(Node *head1, Node *head2,
              Node **head_res, Node **tail_res)
{
    Node *rem_head = NULL, *rem_tail = NULL;
    Node *t1 = head1;
    int qdigit;

    while (t1 != NULL)
    {
        insert_last(&rem_head, &rem_tail, t1->data);

        while (rem_head->data == 0 &&
               rem_head->next != NULL)
        {
            Node *temp = rem_head;
            rem_head = temp->next;
            rem_head->prev = NULL;
            free(temp);
        }

        qdigit = 0;

        while (cmp_div(rem_head, head2) >= 0)
        {
            subtract_div(&rem_head, &rem_tail, head2);
            qdigit++;
        }

        insert_last(head_res, tail_res, qdigit);

        t1 = t1->next;
    }

    while ((*head_res)->data == 0 &&
           (*head_res)->next != NULL)
    {
        Node *temp = *head_res;
        *head_res = temp->next;
        (*head_res)->prev = NULL;
        free(temp);
    }

    free_list(&rem_head, &rem_tail);
}