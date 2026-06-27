#include<stdio.h>

void book_management();
void member_management();
void issue_return_system();
void add_book();
void delete_book();
void search_book();
void update_book();
void display_book();
void issue_book();
void return_book();

struct book{
	int book_id;
	char book_title[50];
	char book_author[30];
	int copies;
};

struct member{
	char member_name[50];
	long long int member_phone;
};
static int member_id=0;
