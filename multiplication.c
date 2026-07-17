#include "header.h"

void multiply(Dlist **head1, Dlist **tail1,Dlist **head2, Dlist **tail2,Dlist **result_head, Dlist **result_tail)
{
    // check if either number is 0
    if ((*head1)->data == 0 && (*head1)->next == NULL ||(*head2)->data == 0 && (*head2)->next == NULL)
    {
        // result is 0
        insert_first(result_head, result_tail, 0);
        return;
    }

    // pointer to traverse second number from least significant digit
    Dlist *temp2 = *tail2;

    // counter to track number of zeros to append
    int zeros = 0;

    // final result list
    Dlist *final_head = NULL;
    Dlist *final_tail = NULL;

    // loop through each digit of second number
    while (temp2 != NULL)
    {
        // reset pointer for first number
        Dlist *temp1 = *tail1;

        // initialize carry
        int carry = 0;

        // temporary list to store partial result
        Dlist *res_head = NULL;
        Dlist *res_tail = NULL;

        // multiply current digit of second number with all digits of first number
        while (temp1 != NULL)
        {
            // compute product including carry
            int prod = temp1->data * temp2->data + carry;

            // store current digit of product
            insert_first(&res_head, &res_tail, prod % 10);

            // update carry
            carry = prod / 10;

            // move to previous digit
            temp1 = temp1->prev;
        }

        // handle remaining carry after multiplication loop
        if (carry > 0)
        {
            insert_first(&res_head, &res_tail, carry);
        }

        // append zeros based on position of digit
        for (int i = 0; i < zeros; i++)
        {
            insert_last(&res_head, &res_tail, 0);
        }

        // if final result list is empty, assign partial result directly
        if (final_head == NULL)
        {
            final_head = res_head;
            final_tail = res_tail;
        }
        else
        {
            // create new list to store sum of final result and partial result
            Dlist *new_head = NULL;
            Dlist *new_tail = NULL;

            // add partial result to accumulated result
            add(&final_head, &final_tail,&res_head, &res_tail,&new_head, &new_tail);

            // update final result list
            final_head = new_head;
            final_tail = new_tail;
        }

        // increment zero count for next iteration
        zeros++;

        // move to next digit in second number
        temp2 = temp2->prev;
    }

    // assign final result to output pointers
    *result_head = final_head;
    *result_tail = final_tail;
}