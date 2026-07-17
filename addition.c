#include "header.h"

void add(Dlist **head1, Dlist **tail1,Dlist **head2, Dlist **tail2,Dlist **res_head, Dlist **res_tail)
{
    // start from the least significant digit (tail) of both lists
    Dlist *temp1 = *tail1;
    Dlist *temp2 = *tail2;

    // initialize carry to 0
    int carry = 0;

    // continue until both lists are fully traversed and no carry remains
    while (temp1 != NULL || temp2 != NULL || carry)
    {
        // initialize values from both lists
        int val1 = 0, val2 = 0;

        // get value from first list if available
        if (temp1 != NULL)
        {
            val1 = temp1->data;

            // move to previous node
            temp1 = temp1->prev;
        }

        // get value from second list if available
        if (temp2 != NULL)
        {
            val2 = temp2->data;

            // move to previous node
            temp2 = temp2->prev;
        }

        // compute sum including carry
        int res = val1 + val2 + carry;

        // update carry
        carry = res / 10;

        // get the digit to store
        res = res % 10;

        // insert result at the beginning of result list
        insert_first(res_head, res_tail, res);
    }
}

