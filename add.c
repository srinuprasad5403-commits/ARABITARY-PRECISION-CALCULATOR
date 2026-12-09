#include "header.h"

void addition(Node *tail1, Node *tail2,
              Node **head_res, Node **tail_res)
{
    Node *temp1 = tail1;
    Node *temp2 = tail2;

    int sum, carry = 0;

    while (temp1 != NULL && temp2 != NULL)
    {
        sum = temp1->data + temp2->data + carry;

        carry = sum / 10;

        insert_first(head_res, tail_res, sum % 10);

        temp1 = temp1->prev;
        temp2 = temp2->prev;
    }

    while (temp1 != NULL)
    {
        sum = temp1->data + carry;

        carry = sum / 10;

        insert_first(head_res, tail_res, sum % 10);

        temp1 = temp1->prev;
    }

    while (temp2 != NULL)
    {
        sum = temp2->data + carry;

        carry = sum / 10;

        insert_first(head_res, tail_res, sum % 10);

        temp2 = temp2->prev;
    }

    if (carry)
        insert_first(head_res, tail_res, carry);
}
