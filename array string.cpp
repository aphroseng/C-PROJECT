#include<stdio.h>
#include<string.h>
#include<stdlib.h>

int main(){
	//string function
//	strlen
//	strcmp
//	strncmp etc



	//string array use 2dimention aray where first number represent number of string and second number represent size of string
//	example:
		/*int i;
		char x[5][50]={"alice","elic"};
		for(i=0; i<=5; i++){
			printf("names is %d:%s\n", i+1,x[i]);
		}*/
	//array doen`t  acept str as keyword but you can use identifie %s for char: char use single cot while string use double cot
	
	//method 1: using character  list
	//ex:
//		char name[2][6]={{'h','e','l','l','o','\0'},{'h','e','l','l','o','\0'}};
//		printf("message:%c\n", name[1][2]); 
	
	//method 2: using string literal
//	char name[20]="hello";
    // printf("length:%zu\n",strlen(name));  // displas length  remember to use zu as identfie in string function
    // printf("size of string:%zu bytes",sizeof(name));  //display size of string
	 //for one character	printf("message:%c\n", name[4]);
//	printf("message:%c\n", name[2]);
//	printf("message:%s\n", name); // for many string
	//using for loop
	
	
	
	
	//pointer: is variable that stores the memory addres of other variable  . or is like box with something inside on it ex int age =25; 
	//& location, *acces value through pointer
	//array name is pointer itself becouse point to first element [0]
	//function is block of code that used to perform specific task. best for easy to read,test, debug and reuse.
	//of function1. predefined function,2.user defined function
	//function steps declaration(prototype),definition ,and function call.
	//4 categories in uses defined 
	1function with no orgument and no return value  we use voind like void
	2.function with orgument and no return value
	3function with no orgument and but return value
	41function with orgument and  return value
	
	int x=10;
	int*ptr;
	ptr=&x;
	
	printf("value of x=%d\n" ,x);
	printf("address of x=%d\n" ,&x);
	printf("pointer of x=%d\n" ,ptr);
	printf("value through pointer %d\n" ,*ptr);
	
//	int arr[5]={10,20,30,40,50};
//	int *ptr=arr;
//	
	return 0;
}