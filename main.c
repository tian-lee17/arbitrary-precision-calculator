#include "header.h"

// function to print the result stored in the linked list
void print_result(Dlist *head, int sign)
{
    // if list is empty, print 0
    if (head == NULL)
    {
        printf("0\n");
        return;
    }

    // skip leading zeros
    while (head->data == 0 && head->next != NULL)
        head = head->next;

    // print negative sign if required and result is not zero
    if (sign == -1 && !(head->data == 0 && head->next == NULL))
        printf("-");

    // print each digit
    while (head != NULL)
    {
        printf("%d", head->data);
        head = head->next;
    }

    // print newline
    printf("\n");
}

// function to insert a digit at the end of the list
void store_into_list(Dlist **head, Dlist **tail, int data)
{
    // allocate memory for new node
    Dlist *new = malloc(sizeof(Dlist));

    // check allocation failure
    if (new == NULL)
        return;

    // initialize node
    new->data = data;
    new->prev = NULL;
    new->next = NULL;

    // if list is empty
    if (*head == NULL)
    {
        *head = new;
        *tail = new;
    }
    else
    {
        // link new node at the end
        new->prev = *tail;
        (*tail)->next = new;
        *tail = new;
    }
}

// function to validate if string is a valid number
int is_valid_number(char *str)
{
    // index for traversal
    int i = 0;

    // skip negative sign if present
    if (str[0] == '-')
        i = 1;

    // check for empty string after '-'
    if (str[i] == '\0')
        return 0;

    // check all characters are digits
    while (str[i] != '\0')
    {
        if (str[i] < '0' || str[i] > '9')
            return 0;
        i++;
    }

    // valid number
    return 1;
}

int main(int argc, char *argv[])
{
    // validate number of arguments
    if (argc != 4)
    {
        printf("Usage: ./a.out <num1> <op> <num2>\n");
        return FAILURE;
    }

    // validate operator length
    if (argv[2][1] != '\0')
    {
        printf("Invalid operator length!\n");
        return FAILURE;
    }

    // store operator
    char op = argv[2][0];

    // check valid operator
    if (op != '+' && op != '-' && op != '*' && op != '/')
    {
        printf("Invalid operator!\n");
        return FAILURE;
    }

    // validate first number
    if (!is_valid_number(argv[1]))
    {
        printf("Invalid number: %s\n", argv[1]);
        return FAILURE;
    }

    // validate second number
    if (!is_valid_number(argv[3]))
    {
        printf("Invalid number: %s\n", argv[3]);
        return FAILURE;
    }

    // initialize signs
    int sign1 = 1, sign2 = 1, result_sign = 1;

    // check if first number is negative
    if (argv[1][0] == '-')
        sign1 = -1;

    // check if second number is negative
    if (argv[3][0] == '-')
        sign2 = -1;

    // initialize linked lists
    Dlist *head1 = NULL, *tail1 = NULL;
    Dlist *head2 = NULL, *tail2 = NULL;

    // index for traversal
    int i = 0;

    // skip sign for first number
    if (argv[1][0] == '-')
        i = 1;

    // store digits of first number into list
    while (argv[1][i] != '\0')
    {
        store_into_list(&head1, &tail1, argv[1][i] - '0');
        i++;
    }

    // reset index
    i = 0;

    // skip sign for second number
    if (argv[3][0] == '-')
        i = 1;

    // store digits of second number into list
    while (argv[3][i] != '\0')
    {
        store_into_list(&head2, &tail2, argv[3][i] - '0');
        i++;
    }

    // initialize result list
    Dlist *result_head = NULL;
    Dlist *result_tail = NULL;

    // perform addition
    if (op == '+')
    {
        // same sign addition
        if (sign1 == sign2)
        {
            add(&head1, &tail1, &head2, &tail2, &result_head, &result_tail);
            result_sign = sign1;
        }
        else
        {
            // compare magnitudes
            int cmp = compare_list(&head1, &head2);

            if (cmp == LIST1_GREATER)
            {
                sub(&head1, &tail1, &head2, &tail2, &result_head, &result_tail);
                result_sign = sign1;
            }
            else if (cmp == LIST2_GREATER)
            {
                sub(&head2, &tail2, &head1, &tail1, &result_head, &result_tail);
                result_sign = sign2;
            }
            else
            {
                insert_first(&result_head, &result_tail, 0);
                result_sign = 1;
            }
        }
    }

    // perform subtraction
    else if (op == '-')
    {
        // different signs → addition
        if (sign1 != sign2)
        {
            add(&head1, &tail1, &head2, &tail2, &result_head, &result_tail);
            result_sign = sign1;
        }
        else
        {
            int cmp = compare_list(&head1, &head2);

            if (cmp == LIST1_GREATER)
            {
                sub(&head1, &tail1, &head2, &tail2, &result_head, &result_tail);
                result_sign = sign1;
            }
            else if (cmp == LIST2_GREATER)
            {
                sub(&head2, &tail2, &head1, &tail1, &result_head, &result_tail);
                result_sign = -sign1;
            }
            else
            {
                insert_first(&result_head, &result_tail, 0);
                result_sign = 1;
            }
        }
    }

    // perform multiplication
    else if (op == '*')
    {
        multiply(&head1, &tail1, &head2, &tail2, &result_head, &result_tail);
        result_sign = sign1 * sign2;
    }

    // perform division
    else if (op == '/')
    {
        divide(&head1, &tail1, &head2, &tail2, &result_head, &result_tail);
        result_sign = sign1 * sign2;
    }

    // print final result
    printf("Result: ");
    print_result(result_head, result_sign);

    return SUCCESS;
}
