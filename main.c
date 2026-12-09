#include "header.h"
int main(int argc, char *argv[])
{
    Node *head1 = NULL, *tail1 = NULL;
    Node *head2 = NULL, *tail2 = NULL;
    Node *head_res = NULL, *tail_res = NULL;

    int sign1 = 1, sign2 = 1, result_sign = 1;
    int cmp;
    char op;
    // Validate command line arguments
    if (validate_cla(argc, argv) == FAILURE)
    {
        return FAILURE;
    }
    op = argv[2][0];
    // Check first number sign
    if (argv[1][0] == '-')
        sign1 = -1;
    // Check second number sign
    if (argv[3][0] == '-')
        sign2 = -1;

    // Store numbers in linked lists
    store_number(argv[1], &head1, &tail1);
    store_number(argv[3], &head2, &tail2);

    // Multiplication
    if (op == '*' || op == 'X' || op == 'x')
    {
        multiplication(head1, head2,
                      &head_res, &tail_res);

        result_sign = sign1 * sign2;
    }

    // Division
    else if (op == '/')
    {
        if (head2->data == 0 && head2->next == NULL)
        {
            printf("Error: Division by zero\n");

            free_list(&head1, &tail1);
            free_list(&head2, &tail2);

            return FAILURE;
        }

        division(head1, head2,
                 &head_res, &tail_res);

        result_sign = sign1 * sign2;
    }

    // Addition and Subtraction
    else
    {
        // Subtraction: change second number sign
        if (op == '-')
            sign2 = -sign2;

        // Same signs: Addition
        if (sign1 == sign2)
        {
            addition(tail1, tail2,
                     &head_res, &tail_res);

            result_sign = sign1;
        }

        // Different signs: Subtraction
        else
        {
            cmp = compare(head1, head2);

            if (cmp == 0)
            {
                insert_last(&head_res, &tail_res, 0);
                result_sign = 1;
            }
            else if (cmp > 0)
            {
                subtraction(head1, head2,
                           &head_res, &tail_res);

                result_sign = sign1;
            }
            else
            {
                subtraction(head2, head1,
                           &head_res, &tail_res);

                result_sign = sign2;
            }
        }
    }

    // Print output
    printf("Operand 1: %s\n", argv[1]);
    printf("Operator : %c\n", op);
    printf("Operand 2: %s\n", argv[3]);
    printf("Result   : ");
    if (result_sign == -1 &&
        !(head_res->data == 0 &&
          head_res->next == NULL))
    {
        printf("-");
    }
    print_list(head_res);
    // Free allocated memory
    free_list(&head1, &tail1);
    free_list(&head2, &tail2);
    free_list(&head_res, &tail_res);
    return SUCCESS;
}