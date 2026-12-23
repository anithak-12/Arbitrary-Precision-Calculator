#include "Dlist.h"
int valid(char *op1,Dlist **head,Dlist **tail,int *sign){
    int i=0;
    *sign=1;
    if(op1[0]=='+' || op1[0]=='-'){
        if(op1[0]=='-')
            *sign=-1;
        i=1;
    }
    if(op1[i]=='\0')  
        return 0; 
    while(op1[i]){
        if(op1[i]>='0' && op1[i]<='9'){
            int data=op1[i]-'0';
     dl_insert_last(head,tail,data);
        }
       else
          return 0;
     i++;
    }
    return 1;
}