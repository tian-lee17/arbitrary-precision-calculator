#include "header.h"

void remove_leading_zeros(Dlist **head, Dlist **tail)
{
    // remove nodes with value 0 from the beginning while more nodes exist
    while (*head != NULL && (*head)->data == 0 && (*head)->next != NULL)
    {
        // store current head in temp
        Dlist *temp = *head;

        // move head to next node
        *head = (*head)->next;

        // update previous pointer of new head
        (*head)->prev = NULL;

        // free removed node
        free(temp);
    }

    // update tail if only one node remains
    if (*head != NULL && (*head)->next == NULL)
    {
        *tail = *head;
    }
}

void divide(Dlist **head1, Dlist **tail1,Dlist **head2, Dlist **tail2,Dlist **res_head, Dlist **res_tail)
{
    // check for division by zero
    if ((*head2)->data == 0 && (*head2)->next == NULL)
    {
        printf("Error: Division by zero\n");
        return;
    }

    // if dividend is smaller than divisor, result is 0
    if (compare_list(head1, head2) == LIST2_GREATER)
    {
        insert_first(res_head, res_tail, 0);
        return;
    }

    // initialize quotient counter
    int count = 0;

    // create temporary list to hold dividend
    Dlist *temp_head = NULL;
    Dlist *temp_tail = NULL;

    // copy dividend into temporary list
    Dlist *curr = *head1;
    while (curr != NULL)
    {
        insert_last(&temp_head, &temp_tail, curr->data);
        curr = curr->next;
    }

    // perform repeated subtraction
    while (1)
    {
        // compare temp list with divisor
        int cmp = compare_list(&temp_head, head2);

        // break if temp becomes smaller than divisor
        if (cmp == LIST2_GREATER)
            break;

        // create new list for subtraction result
        Dlist *new_head = NULL;
        Dlist *new_tail = NULL;

        // subtract divisor from temp list
        sub(&temp_head, &temp_tail,head2, tail2,&new_head, &new_tail);

        // remove leading zeros from result
        remove_leading_zeros(&new_head, &new_tail);

        // update temp list with new result
        temp_head = new_head;
        temp_tail = new_tail;

        // increment quotient count
        count++;
    }

    // if quotient is 0
    if (count == 0)
    {
        insert_first(res_head, res_tail, 0);
        return;
    }

    // convert quotient count into linked list
    while (count > 0)
    {
        insert_first(res_head, res_tail, count % 10);
        count /= 10;
    }
}