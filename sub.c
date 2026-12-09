#include "header.h"
void subtraction(Node *head1, Node *head2,
                 Node **head_res, Node **tail_res)
{
    Node *t1 = head1;
    Node *t2 = head2;

    int sub, borrow = 0;

    while (t1->next != NULL)
        t1 = t1->next;

    while (t2->next != NULL)
        t2 = t2->next;

    while (t1 != NULL)
    {
        sub = t1->data - borrow;

        if (t2 != NULL)
        {
            sub = sub - t2->data;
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

        insert_first(head_res, tail_res, sub);

        t1 = t1->prev;
    }

    while ((*head_res)->data == 0 &&
           (*head_res)->next != NULL)
    {
        Node *temp = *head_res;

        *head_res = (*head_res)->next;
        (*head_res)->prev = NULL;

        free(temp);
    }
}
