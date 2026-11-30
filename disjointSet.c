#include <stdio.h>
#include <stdlib.h>
int getindex(int element[],int n,int value){
	for(int i=0;i<n;i++){
		if(element[i]==value){
			return i;
		}
	}
	return -1;
}
int find(int parent[],int i){
	if(parent[i]!=i){
		parent[i]=find(parent,parent[i]);
	}
	return parent[i];
}
void findset(int element[],int parent[],int n,int f){
	int i=getindex(element,n,f);
	if(i==-1){
		printf("Element not found\n");
		return;
	}
	printf("%d belongs to the set with representative %d\n",f,element[find(parent,i)]);
}
void unionset(int element[],int parent[],int n,int a,int b){
	int i=getindex(element,n,a);
	int j=getindex(element,n,b);
	if(i==-1||j==-1){
		printf("Element not found\n");
		return;
	}
	int ri=find(parent,i);
	int rj=find(parent,j);
	if(ri==rj){
		printf("%d and %d are already in the same set\n",a,b);
		return;
	}
	parent[ri]=rj;
	printf("Sets containing %d and %d merged\n",a,b);
}
void display(int element[],int parent[],int n){
	for(int i=0;i<n;i++){
		if(find(parent,i)==i){
			printf("{ ");
			for(int j=0;j<n;j++){
				if(find(parent,j)==i)printf("%d ",element[j]);
			}
			printf("}\n");
		}
	}
}
int main(){
	int n,choice,a,b,f;
	printf("Enter number of elements: ");
	scanf("%d",&n);
	int element[n],parent[n];
	printf("Enter elements: ");
	for(int i=0;i<n;i++){
		scanf("%d",&element[i]);
		parent[i]=i;
	}
	do{
		printf("\nEnter choice\n1.Find\n2.Union\n3.Display\n4.Exit\n");
		scanf("%d",&choice);
		switch(choice){
			case 1:
				printf("Enter an element: ");
				scanf("%d",&f);
				findset(element,parent,n,f);
				break;
			case 2:
				printf("Enter 2 elements: ");
				scanf("%d%d",&a,&b);
				unionset(element,parent,n,a,b);
				break;
			case 3:
				display(element,parent,n);
				break;
			case 4:
				printf("Exiting\n");
				break;
			default:
				printf("Invalid Choice\n");
		}
	}while(choice!=4);
	return 0;
}
