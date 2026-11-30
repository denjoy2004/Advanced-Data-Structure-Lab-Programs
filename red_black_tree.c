#include <stdio.h>
#include <stdlib.h>

#define RED 0
#define BLACK 1

struct node{
    int data,color;
    struct node *left,*right,*parent;
};
struct node *NIL;
struct node *root;
struct node* create(int value){
    struct node *n=malloc(sizeof(*n));
    n->data=value;
    n->color=RED;
    n->left=n->right=n->parent=NIL;
    return n;
}
void leftRotate(struct node *x){
    struct node *y=x->right;
    x->right=y->left;
    if(y->left!=NIL)
        y->left->parent=x;
    y->parent=x->parent;
    if(x->parent==NIL)
        root=y;
    else if(x==x->parent->left)
        x->parent->left=y;
    else
        x->parent->right=y;
    y->left=x;
    x->parent=y;
}
void rightRotate(struct node *x){
    struct node *y=x->left;
    x->left=y->right;
    if(y->right!=NIL)
        y->right->parent=x;
    y->parent=x->parent;
    if(x->parent==NIL)
        root=y;
    else if(x==x->parent->right)
        x->parent->right=y;
    else
        x->parent->left=y;
    y->right=x;
    x->parent=y;
}
void insertFix(struct node *z){
    while(z->parent->color==RED){
        struct node *gp=z->parent->parent;

        if(z->parent==gp->left){
            struct node *uncle=gp->right;
            if(uncle->color==RED){
                z->parent->color=BLACK;
                uncle->color=BLACK;
                gp->color=RED;
                z=gp;
            }
            else{
                if(z==z->parent->right){
                    z=z->parent;
                    leftRotate(z);
                }
                z->parent->color=BLACK;
                z->parent->parent->color=RED;
                rightRotate(z->parent->parent);
            }
        }
        else{
            struct node *uncle=gp->left;
            if(uncle->color==RED){
                z->parent->color=BLACK;
                uncle->color=BLACK;
                gp->color=RED;
                z=gp;
            }
            else{
                if(z==z->parent->left){
                    z=z->parent;
                    rightRotate(z);
                }
                z->parent->color=BLACK;
                z->parent->parent->color=RED;
                leftRotate(z->parent->parent);
            }
        }
    }
    root->color=BLACK;
}
void insert(int value){
    struct node *parent=NIL,*cur=root;

    while(cur!=NIL){
        parent=cur;
        if(value<cur->data)
            cur=cur->left;
        else if(value>cur->data)
            cur=cur->right;
        else{
            printf("Value already exists\n");
            return;
        }
    }
    struct node *z=create(value);
    z->parent=parent;

    if(parent==NIL)
        root=z;
    else if(value<parent->data)
        parent->left=z;
    else
        parent->right=z;

    insertFix(z);
}
struct node* find(int value){
    struct node *cur=root;
    while(cur!=NIL&&cur->data!=value)
        cur=(value<cur->data)?cur->left:cur->right;
    return cur;
}
void search(int value){
    if(find(value)!=NIL)
        printf("Node found\n");
    else
        printf("Node not found\n");
}
void transplant(struct node *u,struct node *v){
    if(u->parent==NIL)
        root=v;
    else if(u==u->parent->left)
        u->parent->left=v;
    else
        u->parent->right=v;

    v->parent=u->parent;
}
void deleteFix(struct node *x){
    while(x!=root&&x->color==BLACK){
        if(x==x->parent->left){
            struct node *w=x->parent->right;

            if(w->color==RED){
                w->color=BLACK;
                x->parent->color=RED;
                leftRotate(x->parent);
                w=x->parent->right;
            }

            if(w->left->color==BLACK&&w->right->color==BLACK){
                w->color=RED;
                x=x->parent;
            }
            else{
                if(w->right->color==BLACK){
                    w->left->color=BLACK;
                    w->color=RED;
                    rightRotate(w);
                    w=x->parent->right;
                }
                w->color=x->parent->color;
                x->parent->color=BLACK;
                w->right->color=BLACK;
                leftRotate(x->parent);
                x=root;
            }
        }
        else{
            struct node *w=x->parent->left;

            if(w->color==RED){
                w->color=BLACK;
                x->parent->color=RED;
                rightRotate(x->parent);
                w=x->parent->left;
            }

            if(w->left->color==BLACK&&w->right->color==BLACK){
                w->color=RED;
                x=x->parent;
            }
            else{
                if(w->left->color==BLACK){
                    w->right->color=BLACK;
                    w->color=RED;
                    leftRotate(w);
                    w=x->parent->left;
                }
                w->color=x->parent->color;
                x->parent->color=BLACK;
                w->left->color=BLACK;
                rightRotate(x->parent);
                x=root;
            }
        }
    }
    x->color=BLACK;
}
void deleteNode(int value){
    struct node *z=find(value);
    if(z==NIL)
    {
        printf("Node not found\n");
        return;
    }

    struct node *y=z,*x;
    int originalColor=y->color;

    if(z->left==NIL){
        x=z->right;
        transplant(z,z->right);
    }
    else if(z->right==NIL){
        x=z->left;
        transplant(z,z->left);
    }
    else{
        y=z->right;
        while(y->left!=NIL)
            y=y->left;

        originalColor=y->color;
        x=y->right;

        if(y->parent==z)
            x->parent=y;
        else
        {
            transplant(y,y->right);
            y->right=z->right;
            y->right->parent=y;
        }

        transplant(z,y);
        y->left=z->left;
        y->left->parent=y;
        y->color=z->color;
    }

    free(z);

    if(originalColor==BLACK)
        deleteFix(x);
}
void inorder(struct node *node){
    if(node==NIL)
        return;

    inorder(node->left);
    printf("%d(%c) ",node->data,node->color==RED?'R':'B');
    inorder(node->right);
}

void main(){
    int choice,value;

    NIL=malloc(sizeof(*NIL));
    NIL->color=BLACK;
    NIL->left=NIL->right=NIL->parent=NIL;
    root=NIL;

    do{
        printf("\n\n1.Insert");
        printf("\n2.Search");
        printf("\n3.Delete");
        printf("\n4.Display");
        printf("\n5.Exit");

        printf("\nEnter choice: ");
        scanf("%d",&choice);

        switch(choice){
            case 1:
                printf("Enter value: ");
                scanf("%d",&value);
                insert(value);
                break;

            case 2:
                printf("Enter value to search: ");
                scanf("%d",&value);
                search(value);
                break;

            case 3:
                printf("Enter value to delete: ");
                scanf("%d",&value);
                deleteNode(value);
                break;

            case 4:
                printf("Inorder: ");
                inorder(root);
                break;

            case 5:
            	printf("Exited\n");
            	break;

            default:
                printf("Invalid choice");
        }
    }while(choice!=5);
}
