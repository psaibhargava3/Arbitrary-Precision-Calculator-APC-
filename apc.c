#include <stdio.h>
#include "apc.h"
#include <stdlib.h>
#include <string.h>

int read_and_validate_arguments(char*argv[])
{
	int i=0;
        if(argv[1][i] == '-' || argv[1][i] == '+')
    	{
        	i++;
    	}

    	if(argv[1][i] == '\0')
    	{
        	printf("Invalid operand\n");
        	return FAILURE;
    	}

	while(argv[1][i] != '\0')
	{
		if(argv[1][i] < '0' || argv[1][i] > '9')
		{
    			printf("Invalid operand\n");
    			return FAILURE;
		}
		i++;
	}
	
	if(!(strcmp(argv[2], "+") == 0 || strcmp(argv[2], "-") == 0 || strcmp(argv[2], "x") == 0 || strcmp(argv[2], "/") == 0))
	{
    		
    		printf("Invalid operator\n");
    		return FAILURE;
	}
	i=0;
	if(argv[3][i] == '-' || argv[1][i] == '+')
        {
                i++;
        }

        if(argv[3][i] == '\0')
        {
                printf("Invalid operand\n");
                return FAILURE;
        }
	while(argv[3][i] != '\0')
	{
		if(argv[3][i] < '0' || argv[3][i] > '9')
        	{
                	printf("Invalid operand\n");
                	return FAILURE;
       		}
		i++;
	}	
	return SUCCESS;
}
int find_larger_smaller_operand(Dlist *head1,Dlist *tail1,Dlist *head2,Dlist *tail2,char*argv[])
{
	if(strlen(argv[1]) < strlen(argv[3]))
		return 2;
	else if(strlen(argv[1]) > strlen(argv[3]))
		return 1;
	else if(strlen(argv[1]) == strlen(argv[3]))
	{
		while(head1 != NULL)
		{
			if(head1 -> data > head2 -> data)
			{
				return 1;
			}
			else if(head1 ->data < head2 -> data)
			{
				return 2;
			}	
			head1 = head1 -> next;
			head2 = head2 -> next;
		}
		return 0;
	
	}
}



int create_linked_list1(Dlist **head1, Dlist **tail1,char *str)
{
	int i=0;
	if(str[0] == '-')
		i++;
	while(str[i] != '\0')
	{
		
		int num = str[i] - '0';
		if (insert_last_l1(head1, tail1,num) == FAILURE) 
		{
			printf("INFO : Insertion Failure\n");
			return FAILURE;
		}
		i++;
	}
	return SUCCESS;
}
int insert_last_l1(Dlist **head1,Dlist **tail1,int num)
{

	Dlist *new = malloc(sizeof(Dlist));
	new -> data = num;
	 new->prev = NULL;
    	if(*head1 == NULL)
    	{
        	new -> next = *head1;
        	*head1 = new;
        	*tail1 = new;
		(*tail1) -> next = NULL;
		new -> prev = NULL;
        	return SUCCESS;
    	}
    	(*tail1) -> next = new;
    	new -> prev = *tail1;
    	*tail1 = new;
	(*tail1) -> next = NULL;
    	return SUCCESS;
}
int create_linked_list2(Dlist **head2, Dlist **tail2,char *str)
{
        int i=0;
	if(str[1] == '-')
		i++;
        while(str[i] != '\0')
        {
                int num = str[i] - '0';
                if (insert_last_l2(head2, tail2,num) == FAILURE)
                {
                        printf("INFO : Insertion Failure\n");
                        return FAILURE;
                }
                i++;
        }
        return SUCCESS;
}
int insert_last_l2(Dlist **head2,Dlist **tail2,int num)
{
        
        Dlist *new = malloc(sizeof(Dlist));
        new -> data = num;
    new->next = NULL;
        if(*head2 == NULL)
        {
                new -> next = *head2;

                *head2 = new;
                *tail2 = new;
		(*tail2) -> next = NULL;
		new -> prev = NULL;
                return SUCCESS;
        }
        (*tail2) -> next = new;
        new -> prev = *tail2;
        *tail2 = new;
	(*tail2) -> next = NULL;
        return SUCCESS;
}
int addition_operation(Dlist **head1,Dlist **tail1,Dlist **head2,Dlist **tail2,Dlist **headr,Dlist **tailr)
{
	Dlist *temp1 = *tail1;
	Dlist *temp2 = *tail2;

	int carry = 0;
	while(temp1 != NULL || temp2 != NULL)
	{
		int sum = carry;
		if(temp1 != NULL)
		{
			sum = sum + temp1 -> data;
			temp1 = temp1 -> prev;
		}
		if(temp2 != NULL)
		{
			sum = sum + temp2 -> data;
			temp2 = temp2 -> prev;
		}
		int result = sum % 10;
		carry  = sum / 10;
		if(insert_at_first(headr,tailr,result) == FAILURE)
		{
			printf("Insertion Failure.\n");
			return 0;
		}
	}
	if(carry != 0)
	{
    	insert_at_first(headr, tailr, carry);
	}
}
int subtraction_operation(Dlist **head1,Dlist **tail1,Dlist **head2,Dlist **tail2,Dlist **headr,Dlist **tailr)
{
	
        Dlist *temp1 = *tail1;
        Dlist *temp2 = *tail2;
	int borrow = 0;
	while(temp1 != NULL)
	{
		int num1,num2, diff;
		if(temp1 != NULL)
		{
			num1 = temp1 -> data;
	        	temp1 = temp1 -> prev;
		}
		if(temp2 != NULL)
		{
			num2 = temp2 -> data;
			temp2 = temp2 -> prev;
		}
		else
			num2 = 0;
		diff = num1 - num2 - borrow;
		if(diff < 0)
		{
			diff = diff + 10;
			borrow = 1;
		}
		else
			borrow = 0;

		if(insert_at_first(headr,tailr,diff) == FAILURE)
        	{
                        printf("Insertion Failure.\n");
                        return 0;
                }
	}
      while(*headr != NULL && (*headr)->data == 0 &&
      (*headr)->next != NULL)
      {
          Dlist *temp = *headr;
    	  *headr = (*headr)->next;
          (*headr)->prev = NULL;
    	  free(temp);
      }
	return SUCCESS;



}
int multiplication_operation(Dlist **head1,Dlist **tail1,Dlist **head2,Dlist **tail2,Dlist **headr,Dlist**tailr)
{
	Dlist *temp1 = *tail1;
	Dlist *temp2 = *tail2;
	int  mul,carry = 0,ret = 0;
	int first = 1;
	int zerocount = 0;
	while(temp2 != NULL)
	{
		Dlist *temphead = NULL;
		Dlist *temptail = NULL;
		temp1 = *tail1,carry = 0,ret=0;
		while(temp1 != NULL)
		{
			mul = (temp1 -> data) * (temp2 -> data) + carry;
			ret = mul % 10;
			carry = mul / 10;
			if(insert_at_first(&temphead,&temptail,ret) == FAILURE)
                	{
                        	printf("Insertion Failure.\n");
                        	return 0;
                	}
			temp1 = temp1 -> prev;
		}
		if(carry != 0)
		{
			insert_at_first(&temphead,&temptail,carry);
		}
		int i=0;
		while(i<zerocount)
		{
			if(insert_at_last(&temphead,&temptail,0) == FAILURE)
			{
				printf("Insertion zero failure.\n");
				return 0;
			}
			i++;
		}
		if(first == 1)
		{
    			*headr = temphead;
    			*tailr = temptail;
    			first = 0;
		}
		else
		{
    			Dlist *sumhead = NULL;
    			Dlist *sumtail = NULL;

    			if(addition_operation(headr, tailr,&temphead, &temptail,&sumhead, &sumtail) == FAILURE)
    			{
        			return FAILURE;
    			}
			// this is for freeing the result memory
    			Dlist *temp = *headr;
    			Dlist *previous;
    			while(temp != NULL)
    			{
        		previous = temp;
        		temp = temp -> next;
        		free(previous);
     
    			}
    			*headr = NULL;
    			*tailr = NULL;

			// this is for freeing the temporary memory
    			Dlist *tempo = temphead;
    			Dlist *prev;
    			while(tempo != NULL)
    			{
        		prev = tempo;
        		tempo = tempo -> next;
        		free(prev);
     
    			}
    			temphead = NULL;
    			temptail = NULL;

    			*headr = sumhead;
    			*tailr = sumtail;
		}
			
			temp2 = temp2 -> prev;
			zerocount++;
		}
	return SUCCESS;
 
}
int division_operation(Dlist **head1,Dlist **tail1,Dlist **head2,Dlist **tail2,Dlist **headr,Dlist**tailr)
{
	if(zero_find(head2,tail2)==SUCCESS)
	{
		printf("Cannot divide by zero.\n");
		return FAILURE;
	}
	Dlist *resulth = NULL;
	Dlist *resultt = NULL;

        Dlist *qhead = NULL;
        Dlist *qtail = NULL;
        insert_at_first(&qhead,&qtail,0);

	Dlist *onehead = NULL;
        Dlist *onetail = NULL;
        insert_at_first(&onehead,&onetail,1);

	Dlist *qresh = NULL;
        Dlist *qrest = NULL;
	while(compare(head1,head2) >= 0)
	{
		if(subtraction_operation(head1,tail1,head2,tail2,&resulth,&resultt) == FAILURE)
		{
			printf("Subtraction Failure.\n");
			return 0;
		}
		Dlist *temp = *head1;
                Dlist *previous;
                while(temp != NULL)
                {
                	previous = temp;
                        temp = temp -> next;
                        free(previous);

                }
		*head1 = resulth;
		*tail1 = resultt;
		
                resulth = NULL;
                resultt = NULL;

		if(addition_operation(&qhead,&qtail,&onehead,&onetail,&qresh,&qrest) == FAILURE)
		{
			printf("Addition Failure.\n");
			return 0;
		}
		Dlist *tempo = qhead;
                Dlist *previous1;
                while(tempo != NULL)
                {
                previous1 = tempo;
                tempo = tempo -> next;
                free(previous1);

                }
       

		qhead = qresh;
		qtail = qrest;

		qresh = NULL;
		qrest = NULL;
	}
    *headr = qhead;
    *tailr = qtail;

    return SUCCESS;
}
	
int zero_find(Dlist **head2,Dlist **tail2)
{
	Dlist *temp = *head2;
	while(temp != NULL)
	{
		if(temp -> data != 0)
			return FAILURE;
		temp = temp -> next;
	}
	return SUCCESS;
}
int compare(Dlist **head1, Dlist **head2)
{
    Dlist *temp1 = *head1;
    Dlist *temp2 = *head2;

    int count1 = 0, count2 = 0;

    while(temp1 != NULL)
    {
        count1++;
        temp1 = temp1->next;
    }

    while(temp2 != NULL)
    {
        count2++;
        temp2 = temp2->next;
    }

    if(count1 > count2)
        return 1;

    if(count1 < count2)
        return -1;

    temp1 = *head1;
    temp2 = *head2;

    while(temp1 != NULL)
    {
        if(temp1->data > temp2->data)
            return 1;

        if(temp1->data < temp2->data)
            return -1;

        temp1 = temp1->next;
        temp2 = temp2->next;
    }

    return 0;
}
int insert_at_last(Dlist **head,Dlist **tail,int data)
{
	Dlist *new = malloc(sizeof(Dlist));
    	new -> data = data;
	new -> next = NULL;
    	if(*head == NULL)
    	{
        	new -> next = *head;

        	*head = new;
        	*tail = new;
        	return SUCCESS;
    	}
	else
	{
    		(*tail) -> next = new;
    		new -> prev = *tail;
    		*tail = new;
    		return SUCCESS;
	}
	return FAILURE;
}		
int insert_at_first(Dlist **headr,Dlist **tailr,int data)
{
	Dlist *new = malloc(sizeof(Dlist));
	new -> data = data;
      	new -> prev = NULL;
    	if(*headr == NULL)
    	{
        	new -> next = *headr;

        	*headr = new;
        	*tailr = new;
        	return SUCCESS;
    	}
    	else
    	{
        	new -> next = *headr;
        	(*headr) -> prev = new;
        	*headr = new;
        	return SUCCESS;
    	}
    	return FAILURE;
}
