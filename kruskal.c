#include <stdio.h>
struct edge{
	int u,v,w;
};
int main(){
	int n,m,count=0,total=0,parent[20];
	struct edge e[100],temp;
	printf("Enter number of vertices (max 20): ");
	scanf("%d",&n);
	printf("Enter number of edges (max 100): ");
	scanf("%d",&m);

	printf("Enter each edge as: vertex1 vertex2 cost (vertices are 0 to %d)\n",n-1);
	for(int i=0;i<m;i++){
		printf("Edge %d: ",i+1);
		scanf("%d%d%d",&e[i].u,&e[i].v,&e[i].w);
		if(e[i].u<0||e[i].u>=n||e[i].v<0||e[i].v>=n){
			printf("Invalid vertex, enter again\n");
			i--;
		}
	}
	for(int i=0;i<n;i++){
		parent[i]=i;
	}
	for(int i=0;i<m-1;i++){
		for(int j=0;j<m-i-1;j++){
			if(e[j].w>e[j+1].w){
				temp=e[j];
				e[j]=e[j+1];
				e[j+1]=temp;
			}
		}
	}
	printf("\nEdge \tCost\n");
	for(int i=0;i<m&&count<n-1;i++){
		int ru=e[i].u;
		while(parent[ru]!=ru){
			ru=parent[ru];
		}
		int rv=e[i].v;
		while(parent[rv]!=rv){
			rv=parent[rv];
		}
		if(ru!=rv){
			printf("%d - %d \t%d\n",e[i].u,e[i].v,e[i].w);
			parent[ru]=rv;
			total+=e[i].w;
			count++;
		}
	}

	if(count<n-1){
		printf("Graph is not connected\n");
		return 0;
	}
	printf("\nMinimum cost of spanning tree = %d\n",total);
	return 0;
}
