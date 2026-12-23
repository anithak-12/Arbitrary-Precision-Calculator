#ifndef DLL_H
#define DLL_H

#include <stdio.h>
#include <stdlib.h>

#define CALC_SUCCESS          0
#define CALC_ERR_DIV_BY_ZERO  1
#define CALC_ERR_EMPTY        2

typedef struct node
{
	int data;
	struct node *prev;
	struct node *next;
}Dlist;

void dl_insert_first(Dlist **head, Dlist **tail, int data);
void dl_insert_last(Dlist **head, Dlist **tail, int data);
void dl_delete_first(Dlist **, Dlist **);
void transfer(Dlist **,Dlist **,Dlist **,Dlist **);
int dl_delete_list(Dlist **, Dlist **);
void remove_leading_zeros(Dlist **,Dlist **);
int valid(char *, Dlist **, Dlist **,int *);
void addition(Dlist **,Dlist **,Dlist **,Dlist **,Dlist **,Dlist **);
int substraction(Dlist **,Dlist **,Dlist **,Dlist **,Dlist **,Dlist **);
void division(Dlist **,Dlist **,Dlist **,Dlist **,Dlist **,Dlist **,Dlist **,Dlist **);
void multiplication(Dlist **,Dlist **,Dlist **,Dlist **,Dlist **,Dlist **);
void modulus(Dlist **,Dlist **,Dlist **,Dlist **,Dlist **,Dlist **,Dlist **,Dlist **);
int compare(Dlist *, Dlist *);
int check_divisor(const Dlist *);
void print(Dlist *head);
int length(Dlist *);
#endif