#include <stdio.h>
#include <stdlib.h>
void unionSet(int U[],int x[],int y[],int an){
	int result[an];
	for(int i=0;i<an;i++){
		result[i]=x[i]|y[i];
	}
	printf("\n\nUnion bit string: ");
	for(int i=0;i<an;i++){
		printf("%d \t",result[i]);
	}
	printf("\nA U B: ");
	for(int i=0;i<an;i++){
		if(result[i])printf("%d \t",U[i]);
	}
}
void intersection(int U[],int x[],int y[],int an){
	int result[an];
	for(int i=0;i<an;i++){
		result[i]=x[i]&y[i];
	}
	printf("\n\nIntersection bit string: ");
	for(int i=0;i<an;i++){
		printf("%d \t",result[i]);
	}
	printf("\nA n B: ");
	for(int i=0;i<an;i++){
		if(result[i])printf("%d \t",U[i]);
	}
}
void difference(int U[],int x[],int y[],int an,char *name){
	int result[an];
	for(int i=0;i<an;i++){
		result[i]=x[i]&!y[i];
	}
	printf("\n\nDifference (%s) bit string: ",name);
	for(int i=0;i<an;i++){
		printf("%d \t",result[i]);
	}
	printf("\n%s: ",name);
	for(int i=0;i<an;i++){
		if(result[i])printf("%d \t",U[i]);
	}
}
int main(){
	int an,n;
	printf("Enter number of elements in universal set: ");
	scanf("%d",&an);
	printf("Enter number of elements in sets A and B: ");
	scanf("%d",&n);
	int A[an],a[n],b[n],abit[an],bbit[an];
	printf("Enter elements of universal set: ");
	for(int i=0;i<an;i++){
		scanf("%d",&A[i]);
	}
	printf("Enter elements of set A: ");
	for(int i=0;i<n;i++){
		scanf("%d",&a[i]);
	}

	printf("Enter elements of set B: ");
	for(int i=0;i<n;i++){
		scanf("%d",&b[i]);
	}
	printf("\nElements present in the universal set: ");
	for(int i=0;i<an;i++){
		printf("%d \t",A[i]);
	}
	printf("\nElements present in set A: ");
	for(int i=0;i<n;i++){
		printf("%d \t",a[i]);
	}
	printf("\nElements present in set B: ");
	for(int i=0;i<n;i++){
		printf("%d \t",b[i]);
	}
	for(int i=0;i<an;i++){
		abit[i]=bbit[i]=0;
		for(int j=0;j<n;j++){
			if(A[i]==a[j])abit[i]=1;
			if(A[i]==b[j])bbit[i]=1;
		}
	}
	printf("\n\nBit string representation of set A: ");
	for(int i=0;i<an;i++){
		printf("%d \t",abit[i]);
	}
	printf("\nBit string representation of set B: ");
	for(int i=0;i<an;i++){
		printf("%d \t",bbit[i]);
	}
	unionSet(A,abit,bbit,an);
	intersection(A,abit,bbit,an);
	difference(A,abit,bbit,an,"A - B");
	difference(A,bbit,abit,an,"B - A");
	printf("\n");
	return 0;
}
