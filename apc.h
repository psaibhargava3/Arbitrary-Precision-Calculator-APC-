#ifndef APC_H
#define APC_H
#include <string.h>
#include <stdlib.h>

#include <stdio.h>

#define SUCCESS 0
#define FAILURE -1

typedef struct node
{
	int data;
	struct node *prev;
	struct node *next;
}Dlist;

/*typedef struct _Arb_pre_cal
{
	char op1[50];
	char op2[50];
	char operand;
}Arb_pre_cal;*/

int read_and_validate_arguments(char *argv[]);
int create_linked_list1(Dlist **head1, Dlist **tail1, char *str);
int insert_last_l1(Dlist **head1,Dlist **tail1,int num);
int create_linked_list2(Dlist **head2, Dlist **tail2, char *str);
int insert_last_l2(Dlist **head2,Dlist **tail2,int num);
int addition_operation(Dlist **head1,Dlist **tail1,Dlist **head2,Dlist **tail2,Dlist **headr,Dlist**tailr);
int subtraction_operation(Dlist **head1,Dlist **tail1,Dlist **head2,Dlist **tail2,Dlist **headr,Dlist**tailr);
int multiplication_operation(Dlist **head1,Dlist **tail1,Dlist **head2,Dlist **tail2,Dlist **headr,Dlist**tailr);
int division_operation(Dlist **head1,Dlist **tail1,Dlist **head2,Dlist **tail2,Dlist **headr,Dlist**tailr);
//int power_operation(Dlist **head1,Dlist **tail1,Dlist **head2,Dlist **tail2,Dlist **headr,Dlist**tailr);
int insert_at_first(Dlist **headr, Dlist **tailr,int data);
int find_larger_smaller_operand(Dlist *head1,Dlist *tail1,Dlist *head2,Dlist *tail2,char*argv[]);
int insert_at_last(Dlist **head,Dlist **tail,int data);
int compare(Dlist **head1, Dlist **head2);
int zero_find(Dlist **head2,Dlist **tail2);
#endif
