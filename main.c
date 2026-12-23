#include "Dlist.h"
static int is_zero(Dlist *head){
    return head && head->next==NULL && head->data==0;
}

static void print_signed(Dlist *head,int sign){
    printf("RESULT: ");
    if(sign==-1 && !is_zero(head))
        printf("-");
    print(head);
}

static int signed_add(Dlist *h1,Dlist *t1,int s1,Dlist *h2,Dlist *t2,int s2,
                      Dlist **head3,Dlist **tail3){
    int sign=s1;
    if(s1==s2){
        addition(&h1,&t1,&h2,&t2,head3,tail3);
    }
    else{
        if(substraction(&h1,&t1,&h2,&t2,head3,tail3)==-1)
            sign=s2;
    }
    remove_leading_zeros(head3,tail3);
    return sign;
}
int main(int argc, char *argv[]){
    Dlist *head1=NULL, *tail1=NULL;
    Dlist *head2=NULL, *tail2=NULL;
    Dlist *head3=NULL, *tail3=NULL;
    Dlist *head4=NULL, *tail4=NULL;
    if(argc!=4){
        printf("Invalid input!!\n");
        return 0;
    }
    int s1,s2,sign;
    if(!(valid(argv[1],&head1,&tail1,&s1)) ){
         printf("Enter valid operands\n");
        return 0;
    }
    if(!(valid(argv[3],&head2,&tail2,&s2)) ){
        printf("Enter valid operands\n");
        return 0;
    }
    remove_leading_zeros(&head1,&tail1);
    remove_leading_zeros(&head2,&tail2);
    switch(argv[2][0]){
        case '+' :sign= signed_add(head1,tail1,s1,head2,tail2,s2,&head3,&tail3);
                  print_signed(head3,sign); 
                     break;
        case '-' : sign= signed_add(head1,tail1,s1,head2,tail2,-s2,&head3,&tail3);
                  print_signed(head3,sign); 
                     break;
        case 'X' :
        case 'x' : multiplication(&head1,&tail1,&head2,&tail2,&head3,&tail3);
                    remove_leading_zeros(&head3,&tail3);
                    print_signed(head3,s1*s2); 
                     break;
        case '/' : division(&head1,&tail1,&head2,&tail2,&head3,&tail3,&head4,&tail4);
                   if(head3)
                     print_signed(head3,s1*s2);
                   break;
        case '%' : modulus(&head1,&tail1,&head2,&tail2,&head3,&tail3,&head4,&tail4);
                   if(head3)
                   print_signed(head4,s1);
                   break;
        default  : printf("Invalid operator to do the calculation!\n");
                   return 0;
    }


}

