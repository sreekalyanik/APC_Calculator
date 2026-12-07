#include "apc.h"
#include <string.h>

int main(int argc, char *argv[])
{
    Dlist *head1 = NULL;
    Dlist *tail1 = NULL;

    Dlist *head2 = NULL;
    Dlist *tail2 = NULL;

    Dlist *reshead = NULL;
    Dlist *restail = NULL;

    char num1[1000];
    char num2[1000];

    char operator;

    int sign1 = 1;
    int sign2 = 1;
    int result_sign = 1;
    int cmp;
    int len;
    int i;
    
    if (argc == 4)
    {
        strcpy(num1, argv[1]);
        strcpy(num2, argv[3]);

        operator = argv[2][0];
    }
    else if (argc == 2)
    {
        char *expression = argv[1];
        int op_position = -1;

        len = strlen(expression);
        for (i = 1; i < len; i++)
        {
            if (expression[i] == '+' ||
                expression[i] == '-' ||
                expression[i] == '*' ||
                expression[i] == '/')
            {
                op_position = i;
                break;
            }
        }

        if (op_position == -1)
        {
            printf("ERROR: Invalid expression\n");
            return FAILURE;
        }

        operator = expression[op_position];
        strncpy(num1,
                expression,
                op_position);

        num1[op_position] = '\0';

        /*
         * Copy second number
         */
        strcpy(num2,
               expression + op_position + 1);
    }

    else
    {
        printf("Usage: %s <number1> <operator> <number2>\n",
               argv[0]);

        printf("Example: %s -123 + 123\n", argv[0]);

        return FAILURE;
    }
    if (operator != '+' &&
        operator != '-' &&
        operator != '*' &&
        operator != '/')
    {
        printf("ERROR: Invalid operator\n");
        return FAILURE;
    }
    if (num1[0] == '-')
    {
        sign1 = -1;
        memmove(num1,
                num1 + 1,
                strlen(num1));
    }
    else if (num1[0] == '+')
    {
        memmove(num1,
                num1 + 1,
                strlen(num1));
    }
    if (num2[0] == '-')
    {
        sign2 = -1;

        memmove(num2,
                num2 + 1,
                strlen(num2));
    }
    else if (num2[0] == '+')
    {
        memmove(num2,
                num2 + 1,
                strlen(num2));
    }
    if (create_list(num1,
                    &head1,
                    &tail1) == FAILURE)
    {
        printf("ERROR: Invalid number\n");
        return FAILURE;
    }
    if (create_list(num2,
                    &head2,
                    &tail2) == FAILURE)
    {
        printf("ERROR: Invalid number\n");

        delete_list(&head1, &tail1);

        return FAILURE;
    }

    switch (operator)
    {
        case '+':
            if (sign1 == sign2)
            {
                addition(head1, tail1,
                         head2, tail2,
                         &reshead, &restail);

                result_sign = sign1;
            }
            else
            {
                cmp = compare_lists(head1, head2);

                if (cmp == 0)
                {
                    insert_at_last(&reshead,
                                   &restail,
                                   0);

                    result_sign = 1;
                }
                else if (cmp > 0)
                {
                    subtraction(head1, tail1,
                                head2, tail2,
                                &reshead, &restail);

                    result_sign = sign1;
                }
                else
                {
                    subtraction(head2, tail2,
                                head1, tail1,
                                &reshead, &restail);

                    result_sign = sign2;
                }
            }

            break;
        case '-':
            sign2 = -sign2;
            if (sign1 == sign2)
            {
                addition(head1, tail1,
                         head2, tail2,
                         &reshead, &restail);

                result_sign = sign1;
            }
            else
            {
                cmp = compare_lists(head1, head2);

                if (cmp == 0)
                {
                    insert_at_last(&reshead,
                                   &restail,
                                   0);

                    result_sign = 1;
                }
                else if (cmp > 0)
                {
                    subtraction(head1, tail1,
                                head2, tail2,
                                &reshead, &restail);

                    result_sign = sign1;
                }
                else
                {
                    subtraction(head2, tail2,
                                head1, tail1,
                                &reshead, &restail);

                    result_sign = sign2;
                }
            }

            break;
        case '*':

            multiplication(head1, tail1,
                            head2, tail2,
                            &reshead, &restail);
            if (sign1 == sign2)
                result_sign = 1;
            else
                result_sign = -1;

            break;
        case '/':

            if (head2->data == 0 &&
                head2->next == NULL)
            {
                printf("ERROR: Division by zero\n");

                delete_list(&head1, &tail1);
                delete_list(&head2, &tail2);

                return FAILURE;
            }

            division(head1, tail1,
                     head2, tail2,
                     &reshead, &restail);

            if (sign1 == sign2)
                result_sign = 1;
            else
                result_sign = -1;

            break;
    }
    remove_leading_zeros(&reshead, &restail);

    if (reshead != NULL &&
        !(reshead->data == 0 &&
          reshead->next == NULL))
    {
        if (result_sign == -1)
        {
            printf("-");
        }
    }

    print_list(reshead);
    delete_list(&head1, &tail1);
    delete_list(&head2, &tail2);
    delete_list(&reshead, &restail);

    return SUCCESS;
}