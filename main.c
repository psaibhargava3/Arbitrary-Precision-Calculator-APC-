#include <stdio.h>
#include "apc.h"

Dlist *head1 = NULL; 
Dlist *tail1 = NULL;
Dlist *head2 = NULL;
Dlist *tail2 = NULL;
Dlist *headr = NULL;
Dlist *tailr = NULL;
Dlist *largerh;
Dlist *largert;
Dlist *smallerh;
Dlist *smallert;
int main(int count,char*argv[])
{
	if(count < 4)
	{
		printf("Invalid number of argumnets.\n");
		return 0;
	}
	if(read_and_validate_arguments(argv) == FAILURE)
	{
		
		printf("Invalid arguments.Not validated.\n");
		return 0;
	}
	if(create_linked_list1(&head1,&tail1,argv[1]) == SUCCESS)
	{
		Dlist *temp = head1;
		printf("Linked list for first operand is created.\n");
		printf("Head1 -> ");
		while(temp != NULL)
		{
			printf("%d <-",temp -> data);
			temp = temp -> next;
			if(temp)
				printf("> ");
		}
		printf(" Tail1\n");

	
	}
	else
	{
		printf("Failed to create list1.\n");
	}
	if(create_linked_list1(&head2,&tail2,argv[3]) == SUCCESS)
        {
		Dlist *temp = head2;
                printf("Linked list for second operand is created.\n");
		printf("Head2 -> ");
                while(temp != NULL)
                {
                        printf("%d <-",temp -> data);
                        temp = temp -> next;
                        if(temp)
                                printf("> ");
                }
                printf(" Tail2\n");

        }
        else
        {
                printf("Failed to create list2.\n");
        }
	int sign = 1;
	int sign1 = 1;
	int sign2 = 1;
	if(argv[1][0] == '-')
		sign1 = sign1 * -1;
	if(argv[3][0] == '-')
		sign2 = sign2 * -1;
	if(strcmp(argv[2], "+") == 0)
	{
		if(sign1 == sign2)
		{
			sign = sign1;
			addition_operation(&head1,&tail1,&head2,&tail2,&headr,&tailr);
		}
		else 
		{
			int ret = compare(&head1,&head2);
			if(ret == 1)
			{
				sign = sign1;
				subtraction_operation(&head1,&tail1,&head2,&tail2,&headr,&tailr);
			}
			else if(ret == -1)
			{
				sign = sign2;
				largerh = head2;
                        	largert= tail2;
                        	smallerh = head1;
                        	smallert = tail1;
                        	subtraction_operation(&largerh,&largert,&smallerh,&smallert,&headr,&tailr);
			}
			else
			{
				sign = 1;
				subtraction_operation(&head1,&tail1,&head2,&tail2,&headr,&tailr);
			}


		}
	}
	else if(strcmp(argv[2],"-") == 0)
	{
		int ret = compare(&head1,&head2);
		if(sign1 == sign2)
		{
			if(ret == 1)
			{
				sign = sign1; 
				subtraction_operation(&head1,&tail1,&head2,&tail2,&headr,&tailr);
			}
			else if(ret == -1)
			{
				sign = -sign1;
		
				largerh = head2;
                                largert= tail2;
                                smallerh = head1;
                                smallert = tail1;
                                subtraction_operation(&largerh,&largert,&smallerh,&smallert,&headr,&tailr);
			}
			else
			{
				sign = 1;
				subtraction_operation(&head1,&tail1,&head2,&tail2,&headr,&tailr);
			}	
		}
		else
		{
				sign = sign1;
				addition_operation(&head1,&tail1,&head2,&tail2,&headr,&tailr);
		}


	}
	else if(strcmp(argv[2],"x") == 0)
	{
		if(sign1 == sign2)
		{
			sign = 1;
			multiplication_operation(&head1,&tail1,&head2,&tail2,&headr,&tailr);
		}
		else
		{
			sign =-1;
			multiplication_operation(&head1,&tail1,&head2,&tail2,&headr,&tailr);
		}
	}
	else if(strcmp(argv[2],"/") == 0)
	{
		if(sign1 == sign2)
                {
                        sign = 1;
                        division_operation(&head1,&tail1,&head2,&tail2,&headr,&tailr);
                }
                else
                {
                        sign =-1;
                        division_operation(&head1,&tail1,&head2,&tail2,&headr,&tailr);
                }
	}
	if(sign == -1 && headr != NULL && headr -> data != 0);
	{
		headr -> data = headr -> data * sign;
	}


	printf("The result of given operation is: \n");
	Dlist *temp = headr;
	printf("Result: ");
	while(temp != NULL)
	{
		printf("%d",temp -> data);
		temp = temp -> next;
		//if(temp)
		//	printf("> ");

	}
	printf("\n");

	return 0;
}




