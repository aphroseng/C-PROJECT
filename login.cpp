#include <stdio.h>
int main(){
	
	int pin;
	int correct_attempt=1;
	int attempt=3;
	int remaining;
	

	while(correct_attempt<=attempt){
	printf("enter your pin \t");
	scanf("%d",& pin);
	if(pin==1234){
		
	printf("acess granted \n");
	
	}
	
	
	else 
	{
	if(correct_attempt==3){
		printf("account locked \n");
	}
	else{
		remaining= attempt-correct_attempt;
		printf("wrong pin. %d attempt remaining  \n ", remaining);
	}}
	correct_attempt++;
	
	
	}
	
	return 0;
	
	
}