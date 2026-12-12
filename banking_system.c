#include<stdio.h>
void check();
void wdm();
void dpstm();
int balance=10000;
int main()

{ int a;

printf("press 1 for check current balance\n");
printf("press 2 for withdrawing money\n");
printf("press 3 for dipositing money\n");
printf("press 4 for exit\n");
 do{ printf("press a number");
 scanf("%d",&a);
 switch(a){
 
   case 1:
     check();
    break;
    case 2:
    wdm();
   break;
   case 3:
  dpstm();
   break;
   case 4:
    printf("Exiting...");
   default:
   printf("invalid choice");}
	 }while (a!=4);
 
}
void check(){
	printf("balnce=Rs.%d\n",balance);
}
void wdm(){
	int wa;
	printf("amount to be withdrawn\n");
	scanf("%d",&wa);
	int amount=balance-wa;
	printf("Amount left = Rs.%d\n",&amount);
	
}
void dpstm(){	int da;
	printf("amount to be deposited");
	scanf("%d",&da);
	int amount=balance+da;
	printf("Total Amount  = Rs.%d",&amount);

}
