#include <stdio.h>
#include <math.h>
int main(){
	int matrix[2][2];
	printf("enter number \n");
	scanf("%d", &matrix);
	for(int i=0; i<2; i++){
	for(int j=0; j<2; j++){
	printf("%d",matrix[i][j]);
		}
	}

	
	return 0;
}