#include "Dlist.h"
void addition (Dlist **head1, Dlist **tail1,Dlist **head2, Dlist **tail2,Dlist **head3, Dlist **tail3){
    int carry=0;
    while(*tail1 || *tail2 || carry!=0){
        int res=0;
        if((*tail1)!=NULL && (*tail2)!=NULL)
            res= (*tail1)->data + (*tail2)->data + carry;
        else if((*tail1)==NULL && (*tail2)!=NULL)
            res=  (*tail2)->data+carry;
        else if((*tail1)!=NULL && (*tail2)==NULL)
            res= (*tail1)->data + carry;
        else 
          if(carry==1){
            res=1;
          }
        if(res>=10){
            res%=10;
            carry=1;
        }
        else{
            carry=0;
        }
        dl_insert_first(head3,tail3,res);
        if((*tail1) !=NULL){
            *tail1=(*tail1)->prev;
        }
        else{
            *tail1=NULL;
        }
          if((*tail2)!=NULL){
            *tail2=(*tail2)->prev;
        }
         else{
            *tail2=NULL;
        }
        

    }
     return;
}

int substraction(Dlist **head1, Dlist **tail1,Dlist **head2, Dlist **tail2,Dlist **head3, Dlist **tail3){
    int sign=1;
    if(compare(*head1,*head2)<0){
        Dlist *temp1=*head1;
        *head1=*head2;
        *head2=temp1;
         Dlist *temp2=*tail1;
        *tail1=*tail2;
        *tail2=temp2;
        sign=-1;
    }
    int borrow=0;
    while(*tail1 || *tail2){
        int number=0;
        if((*tail1)!=NULL)
               number=(*tail1)->data;
        if(borrow){
           number--;
           borrow=0;
        }
        int res=0;
        if((*tail1)!=NULL && (*tail2)!=NULL && number>=(*tail2)->data)
            res= number - (*tail2)->data ;
        else if((*tail1)!=NULL && (*tail2)!=NULL && number<(*tail2)->data){
             number=number+10;
             res= number - (*tail2)->data ;
             borrow=1;
        }
        else if((*tail1)==NULL && (*tail2)!=NULL)
            res=  (*tail2)->data;
        else if((*tail1)!=NULL && (*tail2)==NULL){
            if(number<0){
                number+=10;
                borrow=1;
            }
            res= number;
        }

        if((*tail1) !=NULL){
            *tail1=(*tail1)->prev;
        }
        else{
            *tail1=NULL;
        }
          if((*tail2)!=NULL){
            *tail2=(*tail2)->prev;
        }
         else{
            *tail2=NULL;
        }
        dl_insert_first(head3,tail3,res);
    }
     return sign;

}

void multiplication(Dlist **head1, Dlist **tail1,Dlist **head2, Dlist **tail2,Dlist **head3, Dlist **tail3){
    Dlist *head4=NULL,*tail4=NULL, *head5=NULL, *tail5=NULL;
    Dlist *temp1=*tail1;
    Dlist *temp2=*tail2;
    int count=0;
    while(temp2){
      int carry=0;
      int zero=count;
        while(temp1){
            int num=(temp1->data *temp2->data)+carry;
            if(num>=10){
               carry=num/10;
               num=num%10;
            }
            else{
                carry=0;
            }
            if(count==0)
            dl_insert_first(head3,tail3,num);

            else
            dl_insert_first(&head4,&tail4,num);

            temp1=temp1->prev;
        }
            if(carry!=0){
                if(count==0){
                    dl_insert_first(head3,tail3,carry);
                }
                else  
                   dl_insert_first(&head4,&tail4,carry);
            }
             while(zero){
                dl_insert_last(&head4,&tail4,0);
                zero--;
            }
        if(*head3!=NULL && head4!=NULL){
               addition(head3,tail3,&head4,&tail4,&head5,&tail5);
               dl_delete_list(head3,tail3);
               transfer(head3,tail3,&head5,&tail5);
               dl_delete_list(&head4,&tail4);
               dl_delete_list(&head5,&tail5);
            }
            count++;
        temp2=temp2->prev;
        temp1=*tail1;
    }
    //print(*head3);
}

void division(Dlist **head1, Dlist **tail1,Dlist **head2, Dlist **tail2,Dlist **head3, Dlist **tail3,Dlist**head4, Dlist **tail4){
    if(check_divisor(*head2)==CALC_ERR_DIV_BY_ZERO){
        printf("Error %d: division by zero\n",CALC_ERR_DIV_BY_ZERO);
        return;
    }
    /* long division: bring down one digit of num1 at a time */
    for(Dlist *cur=*head1; cur!=NULL; cur=cur->next){
        dl_insert_last(head4,tail4,cur->data);
        remove_leading_zeros(head4,tail4);

        int count=0;                        /* how many times num2 fits: 0 to 9 */
        while(compare(*head4,*head2)>=0){
            /* copies of the pointers, because substraction moves them */
            Dlist *h1=*head4,*t1=*tail4,*h2=*head2,*t2=*tail2;
            Dlist *rh=NULL,*rt=NULL;
            substraction(&h1,&t1,&h2,&t2,&rh,&rt);
            dl_delete_list(head4,tail4);
            transfer(head4,tail4,&rh,&rt);
            remove_leading_zeros(head4,tail4);
            count++;
        }
        dl_insert_last(head3,tail3,count);
    }
    remove_leading_zeros(head3,tail3);
    return;
}

void modulus(Dlist **head1, Dlist **tail1,Dlist **head2, Dlist **tail2,Dlist **head3, Dlist **tail3,Dlist **head4, Dlist **tail4){
    division(head1,tail1,head2,tail2,head3,tail3,head4,tail4);
    return;
}