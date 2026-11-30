#include<stdio.h>
#include<stdlib.h>
struct node{
	int data;
	struct node *left;
	struct node *right;
	
};
struct node* create(int value){
	struct node *newnode=malloc(sizeof(struct node));
	newnode->data=value;
	newnode->left=newnode->right=NULL;
	return newnode;
	
}
struct node* insert(struct node *root,int value){
	if(!root){
		return create(value);
	}
	else if(value<root->data){
		root->left=insert(root->left,value);
	}
	else if(value>root->data){
		root->right=insert(root->right,value);
	}
	else{
		printf("Value found\n");
	}
	return root;
}
void search(struct node *root,int value){
	if(!root){
		printf("Value not found\n");
    	return;
	}
	else if(value<root->data){
		search(root->left,value);
	}
	else if(value > root->data){
		search(root->right,value);
	}
	else{
		printf("Value found\n");
	}
	
}
struct node* delete(struct node *root,int value){
	if(!root){
		printf("Value not found\n");
		return NULL;
	}
	else if(value<root->data){
		root->left=delete(root->left,value);
	}
	else if(value>root->data){
		root->right=delete(root->right,value);
	}
	else{
        if(!root->left){
            struct node *temp=root->right;
            free(root);
            return temp;
        }
        else if(!root->right){
            struct node *temp=root->left;
            free(root);
            return temp;
        }
        struct node *temp=root->right;

        while(temp->left!=NULL){
            temp=temp->left;
        }
        root->data=temp->data;
        root->right=delete(root->right,temp->data);
    }
    return root;
}
void inorder(struct node *root){
	if(root!=NULL){
		inorder(root->left);
		printf("%d  ",root->data);
		inorder(root->right);
	}
}

void main(){
	struct node *root=NULL;
	int choice,value,key;

	
	do{
		printf("\n1. Insert \n2. Search \n3. Delete \n4. Inorder Traversal \n5.Exit  \n");
		printf("Enter your choice: ");
		scanf("%d",&choice);
		
		switch(choice){
			case 1:
				printf("Enter value  : ");
				scanf("%d",&value);
				root=insert(root,value);
				break;
			case 2: 
				printf("Enter value to be searched  : ");
				scanf("%d",&key);
				search(root,key);
				break;
			case 3:
				printf("Enter value to be deleted  : ");
				scanf("%d",&value);
				root=delete(root,value);
				break;
			case 4:
				inorder(root);
				break;
			case 5:
				printf("Exited\n");
				break;
			default:
				printf("Invalid choice !");
			
		
		}
		
	}while(choice!=5);
	
}
