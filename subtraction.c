#include "header.h"

int compare_list(Dlist **head1, Dlist **head2)
{
    // initialize pointers to traverse both lists
    Dlist *temp1 = *head1;
    Dlist *temp2 = *head2;

    // initialize counters for both lists
    int count1 = 0, count2 = 0;

    // count number of nodes in first list
    while (temp1 != NULL)
    {
        count1++;
        temp1 = temp1->next;
    }

    // count number of nodes in second list
    while (temp2 != NULL)
    {
        count2++;
        temp2 = temp2->next;
    }

    // if first list is longer
    if (count1 > count2)
        return LIST1_GREATER;

    // if second list is longer
    else if (count1 < count2)
        return LIST2_GREATER;

    // reset pointers to heads for digit-wise comparison
    temp1 = *head1;
    temp2 = *head2;

    // compare each digit from most significant side
    while (temp1 != NULL)
    {
        // if digit in first list is greater
        if (temp1->data > temp2->data)
            return LIST1_GREATER;

        // if digit in second list is greater
        else if (temp1->data < temp2->data)
            return LIST2_GREATER;

        // move to next digit
        temp1 = temp1->next;
        temp2 = temp2->next;
    }

    // numbers are equal
    return 0;
}

void sub(Dlist **head1, Dlist **tail1,
         Dlist **head2, Dlist **tail2,
         Dlist **res_head, Dlist **res_tail)
{
    // compare both lists to determine larger number
    int ret = compare_list(head1, head2);

    // if both numbers are equal, result is 0
    if (ret == 0)
    {
        insert_first(res_head, res_tail, 0);
        return;
    }

    // pointers for traversal from least significant digit
    Dlist *temp1;
    Dlist *temp2;

    // decide which number is larger
    if (ret == LIST1_GREATER)
    {
        temp1 = *tail1;
        temp2 = *tail2;
    }
    else
    {
        temp1 = *tail2;
        temp2 = *tail1;
    }

    // initialize borrow
    int borrow = 0;

    // traverse from least significant digit
    while (temp1 != NULL)
    {
        // subtract borrow from current digit
        int val1 = temp1->data - borrow;

        // initialize second value
        int val2 = 0;

        // get value from second list if available
        if (temp2 != NULL)
        {
            val2 = temp2->data;
        }

        // handle borrow condition
        if (val1 < val2)
        {
            val1 += 10;
            borrow = 1;
        }
        else
        {
            borrow = 0;
        }

        // compute result digit
        int res = val1 - val2;

        // insert result at beginning
        insert_first(res_head, res_tail, res);

        // move to previous digit in first list
        temp1 = temp1->prev;

        // move to previous digit in second list if exists
        if (temp2 != NULL)
        {
            temp2 = temp2->prev;
        }
    }
}