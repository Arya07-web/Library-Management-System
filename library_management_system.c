#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include<stdbool.h>

#include "library_header.h"


int main(){
	int ch;
	char choice;
	bool flag;
	do{
		printf("\n-----LIBRARY MANAGEMENT SYSTEM-----");
		printf("\n\n1.Book Management");
		printf("\n2.Member Management");
		printf("\n3.Issue/Return System");
		printf("\n\nEnter your choice: ");
		scanf("%d",&ch);
		switch(ch){
			case 1:
				book_management();
				break;
			case 2:
				member_management();
				break;
			case 3:
				issue_return_system();
				break;
			default:
				printf("Invalid choice");
				break;
		}
		
		printf("\nDo you want to continue in library management system(y/n): ");
		scanf(" %c",&choice);
		if(choice=='y' || choice=='Y')
			flag=true;
		else
			flag=false;
	}while(flag);
	return 0;
}