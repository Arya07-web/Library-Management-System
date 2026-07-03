#include<stdio.h>
#include<string.h>
#include<stdbool.h>
#include<stdlib.h>
#include "library_header.h"

void add_book();
void delete_book();
void search_book();
void update_book();
void display_book();

void book_management(){
	int ch;
	char choice;
	bool flag;
	do{
		printf("\n1.Add Book");
		printf("\n2.Delete Book");
		printf("\n3.Search Book");
		printf("\n4.Update Book Details");
		printf("\n5.Display all Books");
		printf("\n\nEnter your choice: ");
		scanf("%d",&ch);
		switch(ch){
			case 1:
				add_book();
				break;
			case 2:
				delete_book();
				break;
			case 3:
				search_book();
				break;
			case 4:
				update_book();
				break;
			case 5:
				display_book();
				break;
			default:
				printf("Invalid choice");
				break;
		}
		printf("\nDo you want to continue in book management(y/n): ");
		scanf(" %c",&choice);
		if(choice=='y' || choice=='Y')
			flag=true;
		else
			flag=false;
	}while(flag);
}


void add_book(){
	int n;
	printf("How many books you want to add: ");
	scanf("%d",&n);
	
	FILE *fp=NULL;
	fp=fopen("library.txt","a");
	
	struct book *b=NULL;
	b=(struct book*)malloc(n*sizeof(struct book));
	
	for(int i=0;i<n;i++){
		printf("enter book id: ");
		scanf("%d",&b[i].book_id);
		fprintf(fp,"%d",b[i].book_id);
		getchar();
		
		printf("enter book title: ");
		//scanf("%s",b[i].book_title);
		fgets(b[i].book_title,49,stdin);
		b[i].book_title[strcspn(b[i].book_title, "\n")] = '\0';
		fprintf(fp,",%s",b[i].book_title);
		
		printf("enter book author name: ");
		//scanf("%s",b[i].book_author);
		fgets(b[i].book_author,29,stdin);
		b[i].book_author[strcspn(b[i].book_author, "\n")] = '\0';
		fprintf(fp,",%s",b[i].book_author);
		
		printf("enter number of copies: ");
		scanf("%d",&b[i].copies);
		fprintf(fp,",%d",b[i].copies);
		fputs("\n",fp);
	}
	printf("\nBook added successfully");
	fclose(fp);
	free(b);
	b=NULL;
}

void delete_book() {
    int search_id;
    struct book b;
    char str[200];

    printf("Enter book id to delete: ");
    scanf("%d", &search_id);

    FILE *fp = fopen("library.txt", "r");
    FILE *fptr = fopen("library_temp.txt", "w");

    if (fp == NULL || fptr == NULL) {
        printf("File opening error\n");
        return;
    }

    int found = 0;

    while (fgets(str, sizeof(str), fp)) {
        sscanf(str, "%d,%99[^,],%99[^,],%d",
               &b.book_id, b.book_title, b.book_author, &b.copies);

        if (search_id == b.book_id) {
            found = 1;   // book found → skip writing
        } else {
            fprintf(fptr, "%d,%s,%s,%d\n",
                    b.book_id, b.book_title, b.book_author, b.copies);
        }
    }

    fclose(fp);
    fclose(fptr);

    if (!found) {
        printf("\nBook not found\n");
        remove("library_temp.txt");
        return;
    }

   
    fp = fopen("library.txt", "w");
    fptr = fopen("library_temp.txt", "r");

    while (fgets(str, sizeof(str), fptr)) {
        fputs(str, fp);
    }

    fclose(fp);
    fclose(fptr);
    remove("library_temp.txt");

    printf("\nBook deleted successfully\n");
}


void search_book(){
	int search_id;
	printf("enter book id to search: ");
	scanf("%d",&search_id);
	
	char str[100];
	struct book b;
	int found=0;
	
	FILE *fp=NULL;
	fp=fopen("library.txt","r");
	
	while(fgets(str,99,fp)){
		sscanf(str,"%d,%49[^,],%29[^,],%d",&b.book_id,b.book_title,b.book_author,&b.copies);
		if(search_id==b.book_id){
			found=1;
			printf("Book Found");
			printf("\n%d %s %s %d",b.book_id,b.book_title,b.book_author,b.copies);
			break;
		}
	}
	if(!found)
		printf("\nBook not found");
	fclose(fp);
}

void update_book(){
	FILE *fp=NULL;
	fp=fopen("library.txt","r");
	FILE *fptr=NULL;
	fptr=fopen("library_temp.txt","w");
	
	char str1[100],new_title[100],new_author[100];
	int search_id,ch,new_copies;
	struct book b;
	bool updated=false;
	int found=0;
	printf("enter book_id to update: ");
	scanf("%d",&search_id);
	
	while(fgets(str1,99,fp)){
		sscanf(str1, "%d,%99[^,],%99[^,],%d",&b.book_id, b.book_title, b.book_author, &b.copies);
		if(search_id==b.book_id && !updated){
			found=1;
			printf("\n1.update title");
			printf("\n2.update author name");
			printf("\n3.update number of copies");
			printf("\nwhat do you want to update: ");
			scanf("%d",&ch);
			getchar();
			switch(ch){
				case 1:
					printf("enter new title: ");
					fgets(new_title,99,stdin);
					new_title[strcspn(new_title, "\n")] = '\0';
					fprintf(fptr,"%d,%s,%s,%d\n",b.book_id,new_title,b.book_author,b.copies);
					break;
				case 2:
					printf("enter new author name: ");
					fgets(new_author,99,stdin);
					new_author[strcspn(new_author, "\n")] = '\0';
					fprintf(fptr,"%d,%s,%s,%d\n",b.book_id,b.book_title,new_author,b.copies);
					break;
				case 3:
					printf("enter new number of copies: ");
					scanf("%d",&new_copies);
					fprintf(fptr,"%d,%s,%s,%d\n",b.book_id,b.book_title,b.book_author,new_copies);
					break;
				default:
					fprintf(fptr,"%d,%s,%s,%d\n",b.book_id,b.book_title,b.book_author,b.copies);
					break;
			}
			updated=true;
		}
		else{
			fprintf(fptr,"%d,%s,%s,%d\n",b.book_id,b.book_title,b.book_author,b.copies);
		}
	}
	if(!found)
		printf("\nBook not found");
	
	fclose(fp);
	fclose(fptr);
	char str2[100];
	
	fp=fopen("library.txt","w");
	
	fptr=fopen("library_temp.txt","r");
	while(fgets(str2,99,fptr)){
		fprintf(fp,"%s",str2);
	}
	fclose(fp);
	fclose(fptr);
}

void display_book(){
	FILE *fp=NULL;
	fp=fopen("library.txt","r");
	char str[100];
	while(fgets(str,99,fp)){
		printf("%s",str);
	}
}