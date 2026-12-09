
#include "header.h"

void multiplication(Node *head1, Node *head2,
                    Node **head_res, Node **tail_res)
{
    Node *t1, *t2;
    Node *phead = NULL, *ptail = NULL;
    Node *new_head = NULL, *new_tail = NULL;

    int carry, product, shift = 0, i;

    // Move t2 to last digit
    t2 = head2;

    while (t2->next != NULL)
    {
        t2 = t2->next;
    }

    insert_last(head_res, tail_res, 0);

    while (t2 != NULL)
    {
        t1 = head1;

        // Move t1 to last digit
        while (t1->next != NULL)
        {
            t1 = t1->next;
        }

        carry = 0;

        phead = NULL;
        ptail = NULL;

        while (t1 != NULL)
        {
            product = t1->data * t2->data + carry;

            insert_first(&phead, &ptail, product % 10);

            carry = product / 10;

            t1 = t1->prev;
        }

        if (carry)
        {
            insert_first(&phead, &ptail, carry);
        }

        // Add positional zeros
        for (i = 0; i < shift; i++)
        {
            insert_last(&phead, &ptail, 0);
        }

        new_head = NULL;
        new_tail = NULL;

        addition(*tail_res, ptail,
                 &new_head, &new_tail);

        free_list(head_res, tail_res);
        free_list(&phead, &ptail);

        *head_res = new_head;
        *tail_res = new_tail;

        shift++;

        // Move to previous digit
        t2 = t2->prev;
    }
}
