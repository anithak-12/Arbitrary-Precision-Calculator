#include "Dlist.h"
void dl_insert_first(Dlist **head, Dlist **tail, int data)
{
     Dlist *new=malloc(sizeof(Dlist));
     if(!new){
         return;
     }
     new->data=data;
     new->prev=NULL;
     if(*head==NULL){
         *tail=*head=new;
         new->next=NULL;
         return ;
     }
     new->next=*head;
     (*head)->prev =new;
     *head=new;
     return ;
}

void dl_insert_last(Dlist **head, Dlist **tail, int data)
{
     Dlist *new=malloc(sizeof(Dlist));
     if(!new){
         return;
     }
     new->data=data;
     new->next=NULL;
     if(*head==NULL){
         *tail=*head=new;
         new->prev=NULL;
         return;
     }
     new->prev=*tail;
     ( *tail)->next=new;
     *tail=new;
     return;
}
void print(Dlist *head){
    //printf("RESULT : ");
    while(head){
        printf("%d",(head)->data);
        head=(head)->next;
    }
    printf("\n");
    return;
}
int length(Dlist *head){
    int count=0;
    while(head){
       count++;
        head=(head)->next;
    }
    return count;
}


void remove_leading_zeros(Dlist **head,Dlist **tail){
    while(*head != NULL && (*head)->next != NULL && (*head)->data == 0)
    {
        dl_delete_first(head, tail);
    }
}
void dl_delete_first(Dlist **head, Dlist **tail)
{
if(*head==NULL){
    return;
}
if(*head==*tail){
    free(*head);
    *head=*tail=NULL;
    return;
}
*head=(*head)->next;
free((*head)->prev);
(*head)->prev=NULL;
return;
}

int dl_delete_list(Dlist **head, Dlist **tail)
{
if(*head==NULL){
    return 0;
}
while(*tail){
    Dlist *temp=*tail;
    *tail=(*tail)->prev;
    free(temp);
}
*head=NULL;
return 1;
}

int compare(Dlist *a, Dlist *b){
    int diff=length(a)-length(b);
    if(diff!=0)
        return diff;
    while(a && a->data==b->data){
        a=a->next;
        b=b->next;
    }
    return a ? a->data-b->data : 0;
}
void transfer(Dlist **head1,Dlist **tail1,Dlist **head2,Dlist **tail2){
    *head1 = *head2;
    *tail1 = *tail2;
    *head2 = NULL;
    *tail2 = NULL;
}


int check_divisor(const Dlist *head2)
{
    while (head2) {
        if (head2->data != 0)
            return CALC_SUCCESS;
        head2 = head2->next;
    }

    return CALC_ERR_DIV_BY_ZERO;
}