#include<stdio.h>
#include<stdlib.h>
#include<stdbool.h>
#include"library_header.h"
#include<string.h>

void member_management(){
	struct member m;
	FILE *fp=NULL;
	fp=fopen("Member_file.txt","r");
	FILE *fptr=NULL;
	fptr=fopen("Member_file.txt","a");
	char search_name[50],str[100];
	long long int search_phone;
	getchar();
	printf("Enter your name: ");
	fgets(search_name,49,stdin);
	search_name[strcspn(search_name, "\n")] = '\0';
	printf("Enter your phone number: ");
	scanf("%lld",&search_phone);
	getchar();
	m.member_name[0] = '\0';
	if(fp!=NULL){
		while(fgets(str,99,fp)){
			sscanf(str,"%d,%99[^,],%lld",&member_id,m.member_name,&m.member_phone);
			
			if(strcmp(search_name,m.member_name)==0 && search_phone==m.member_phone){
				printf("You are already a member of this library");
				printf("\nYour member id= %d",member_id);
				break;
			}
		}
	}
	member_id=member_id+1;
	if(strcmp(search_name,m.member_name)<0 || strcmp(search_name,m.member_name)>0){
		fprintf(fptr,"%d,%s,%lld\n",member_id,search_name,search_phone);
		printf("\nMember created successfully");
		printf("\nYour member id= %d",member_id);
	}
	if(fp!=NULL) fclose(fp);
	fclose(fptr);
}