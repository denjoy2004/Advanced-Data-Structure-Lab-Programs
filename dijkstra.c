#include <stdio.h>
#define INF 9999
int main()
{
    int n,e,a[10][10]={0};
    int dist[10],visited[10];
    int i,j,u,v,w,source,min;
    printf("Enter number of vertices: ");
    scanf("%d",&n);
    printf("Enter number of edges: ");
    scanf("%d",&e);
    printf("Enter edges and weights:\n");
    for(i=0;i<e;i++)
    {
        scanf("%d %d %d",&u,&v,&w);
        a[u][v]=w;
        a[v][u]=w;
    }
    printf("Adjacency Matrix:\n");
    for(i=0;i<n;i++)
    {
        for(j=0;j<n;j++)
        {
            printf("%d ",a[i][j]);
        }
        printf("\n");
    }
    printf("Enter source vertex: ");
    scanf("%d",&source);
    for(i=0;i<n;i++)
    {
        dist[i]=INF;
        visited[i]=0;
    }
    dist[source]=0;
    for(i=0;i<n;i++)
    {
        min=INF;
        u=-1;
        for(j=0;j<n;j++)
        {
            if(visited[j]==0&&dist[j]<min)
            {
                min=dist[j];
                u=j;
            }
        }
        if(u==-1)
            break;
        visited[u]=1;
        for(j=0;j<n;j++)
        {
            if(a[u][j]>0&&visited[j]==0)
            {
                if(dist[u]+a[u][j]<dist[j])
                {
                    dist[j]=dist[u]+a[u][j];
                }
            }
        }
    }
    printf("\nShortest distances:\n");
    for(i=0;i<n;i++)
    {
        if(dist[i]==INF)
            printf("%d -> %d = No path\n",source,i);
        else
            printf("%d -> %d = %d\n",source,i,dist[i]);
    }
    return 0;
}
