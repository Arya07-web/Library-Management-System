#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<stdbool.h>
#include<time.h>
#include"library_header.h"

void issue_book();
void return_book();

void issue_return_system(){
	int ch;
	char choice;
	bool flag;
	do{
		printf("1.Issue a book");
		printf("\n2.Return book");
		printf("\nenter your choice: ");
		scanf("%d",&ch);
		
		switch(ch){
			case 1:
				issue_book();
				break;
			case 2:
				return_book();
				break;
			default:
				printf("invalid choice");
				break;
		}
		printf("\nDo you want to continue in issue return system(y/n): ");
		scanf(" %c",&choice);
		if(choice=='y' || choice=='Y')
			flag=true;
		else
			flag=false;
	}while(flag);
	
}
			



void issue_book(){
	int id,search_id;
	char str[100],book_name[50],str1[100];
	 time_t t = time(NULL);
    struct tm *d = localtime(&t);

    int day = d->tm_mday;
    int month = d->tm_mon + 1;
    int year = d->tm_year + 1900;

	int found1=0;
	
	struct member m1;
	struct book b1;
	FILE *fp=NULL;
	fp=fopen("library.txt","r");
	FILE *fptr=NULL;
	fptr=fopen("Member_file.txt","r");
	FILE *fp1=NULL;
	fp1=fopen("Issue_Return.txt","a");
	
	printf("enter your member id: ");
	scanf("%d",&id);
	
	while(fgets(str,99,fptr)){
		sscanf(str,"%d,%99[^,],%lld",&search_id,m1.member_name,&m1.member_phone);
					
		if(id==search_id){
			found1=1;
			printf("Enter book name: ");
			getchar();
	
	fgets(book_name,49,stdin);
			book_name[strcspn(book_name, "\n")] = '\0';
			int found = 0;
						
			while (fgets(str1, 99, fp)) {
				sscanf(str1, "%d,%49[^,],%29[^,],%d",&b1.book_id, b1.book_title, b1.book_author, &b1.copies);

				if (strcmp(book_name, b1.book_title) == 0) {
					found = 1;

					if (b1.copies > 0) {
						printf("Book issued successfully");
						printf("\nBook Details : %d, %s, %s",b1.book_id, b1.book_title, b1.book_author);
						fprintf(fp1,"%d= %s,I,%d-%d-%d\n",search_id,b1.book_title,day,month,year);
					} 
					else{
						printf("Book found but no copies available");
					}
					break;
				}
			}

			if (!found) {
				printf("Book is not available");
			}
		}
	}
	if(!found1)
		printf("You are not a member of this library");
	fclose(fp);
	fclose(fptr);
	fclose(fp1);
}

int is_leap_year(int year) {
    if (year % 400 == 0)
        return 1;
    if (year % 100 == 0)
        return 0;
    if (year % 4 == 0)
        return 1;
    return 0;
}
int days_in_month(int month, int year) {
    switch (month) {
        case 1: case 3: case 5: case 7:
        case 8: case 10: case 12:
            return 31;
        case 4: case 6: case 9: case 11:
            return 30;
        case 2:
            return is_leap_year(year) ? 29 : 28;
    }
    return 30;
}
int calculate_days(int d1, int m1, int y1,
                   int d2, int m2, int y2) {
    int days = 0;

    
    if (y1 == y2) {
        if (m1 == m2)
            return d2 - d1;

        days += days_in_month(m1, y1) - d1;

        for (int m = m1 + 1; m < m2; m++)
            days += days_in_month(m, y1);

        days += d2;
        return days;
    }

    
    days += days_in_month(m1, y1) - d1;

    for (int m = m1 + 1; m <= 12; m++)
        days += days_in_month(m, y1);

    
    for (int y = y1 + 1; y < y2; y++)
        days += is_leap_year(y) ? 366 : 365;

    
    for (int m = 1; m < m2; m++)
        days += days_in_month(m, y2);

    days += d2;
    return days;
}

void return_book() {
    int id, member_id;
    int issue_date, issue_month, issue_year;
    int fine = 0;
    char book_name[50];
    char status;
    char str[150];
    int found = 0;

    printf("Enter your member id: ");
    scanf("%d", &id);

    
    time_t t = time(NULL);
    struct tm *d = localtime(&t);

    int curr_day = d->tm_mday;
    int curr_month = d->tm_mon + 1;
    int curr_year = d->tm_year + 1900;

    FILE *fp = fopen("Issue_Return.txt", "r");
    FILE *ft = fopen("temp.txt", "w");

    if (!fp || !ft) {
        printf("File error\n");
        return;
    }

    while (fgets(str, sizeof(str), fp)) {

        if (sscanf(str, "%d= %49[^,],%c,%d-%d-%d",
                   &member_id, book_name, &status,
                   &issue_date, &issue_month, &issue_year) == 6) {

            if (member_id == id && (status == 'I' || status == 'i')) {

                int days = calculate_days(
                    issue_date, issue_month, issue_year,
                    curr_day, curr_month, curr_year
                );

                if (days > 15)
                    fine = 100;

                fprintf(ft, "%d= %s,R,%d-%d-%d,%d\n",
                        member_id, book_name,
                        issue_date, issue_month, issue_year,
                        fine);

                printf("\nBook Returned Successfully\n");
                printf("Book Name : %s\n", book_name);
                printf("No of days: %d\n", days);
                printf("Fine      : Rs.%d\n", fine);

                found = 1;
            } else {
                fputs(str, ft);
            }
        }
    }

    fclose(fp);
    fclose(ft);

    remove("Issue_Return.txt");
    rename("temp.txt", "Issue_Return.txt");

    if (!found)
        printf("\nNo issued book found for this member.\n");
}


			