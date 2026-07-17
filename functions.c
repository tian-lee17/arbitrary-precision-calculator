#include "header.h"

int insert_first(Dlist **head, Dlist **tail, int data)
{
    // create a new node and allocate memory
    Dlist *new = malloc(sizeof(Dlist));

    // check for memory allocation failure
    if (new == NULL)
        return FAILURE;

    // initialize node data
    new->data = data;

    // initialize links to NULL
    new->prev = NULL;
    new->next = NULL;

    // check if the list is empty
    if (*head == NULL)
    {
        // make new node as both head and tail
        *head = new;
        *tail = new;
    }
    else
    {
        // link new node to current head
        new->next = *head;

        // update previous pointer of old head
        (*head)->prev = new;

        // update head to new node
        *head = new;
    }

    // return success
    return SUCCESS;
}


// insert node at the end of the list
int insert_last(Dlist **head, Dlist **tail, int data)
{
    // create a new node and allocate memory
    Dlist *new = malloc(sizeof(Dlist));

    // check for memory allocation failure
    if (new == NULL)
        return FAILURE;

    // initialize node data
    new->data = data;

    // initialize links to NULL
    new->prev = NULL;
    new->next = NULL;

    // check if the list is empty
    if (*head == NULL)
    {
        // make new node as both head and tail
        *head = new;
        *tail = new;

        // return success
        return SUCCESS;
    }

    // link new node with current tail
    new->prev = *tail;

    // update next pointer of old tail
    (*tail)->next = new;

    // update tail to new node
    *tail = new;

    // return success
    return SUCCESS;
}