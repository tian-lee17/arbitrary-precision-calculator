
#include<stdio.h>
#include<string.h>
#include<stdlib.h>

#define FAILURE -1
#define SUCCESS 0
#define LIST1_GREATER 1
#define LIST2_GREATER 2


//define the doubly inked list
typedef struct dll
{
    struct dll * prev;
    struct dll *next;
    int data;
}Dlist;

void print_result(Dlist *head,int sign);
void store_into_list(Dlist **head,Dlist **tail,int data);
int is_valid_number(char *str);
void remove_leading_zeros(Dlist **head, Dlist **tail);

int insert_first(Dlist **head, Dlist **tail, int data);
int insert_last(Dlist **head, Dlist **tail, int data);

void add(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2,Dlist **res_head, Dlist **res_tail);
void multiply(Dlist **head1, Dlist **tail1,Dlist **head2, Dlist **tail2,Dlist **result_head, Dlist **result_tail);
void divide(Dlist **head1, Dlist **tail1,Dlist **head2, Dlist **tail2,Dlist **res_head, Dlist **res_tail);
int compare_list(Dlist **head1,Dlist **head2);
void sub(Dlist **head1, Dlist **tail1,Dlist **head2, Dlist **tail2,Dlist **res_head, Dlist **res_tail);





