/*A menu program to perform certain operations on BST using Linked List*/
#include<stdio.h>
#include<stdlib.h>
struct node
{
	struct node *left;
	int info;
	struct node *right;
};
typedef struct node* bstnode;
bstnode insert(bstnode,int);
bstnode delete(bstnode,int);
bstnode search(bstnode,int);
bstnode findmin(bstnode);
bstnode findmax(bstnode);
void preorder(bstnode);
void inorder(bstnode);
void postorder(bstnode);
int main()
{
	bstnode t=NULL,temp;
	int x,ch=1;
	while(ch!=9)
	{
		printf("\n Menu \n 1.Insert \n 2.Findmin \n 3.Findmax \n 4.Delete \n 5.Search \n 6.Preorder \n 7.Inorder \n 8.Postorder \n 9.Quit \n Enter your choice:");
		scanf("%d", &ch);
		switch(ch)
		{
			case 1:printf("\nEnter element to Insert:");
			       scanf("%d", &x);
			       t=insert(t,x);
			       break;
			case 2:temp=t;
			       temp=findmin(t);
			       if(temp==NULL)
				       printf("min is not found!");
			       else
				       printf("min is %d",temp->info);
			       break;
			case 3:temp=t;
			       temp=findmax(t);
			       if(temp==NULL)
				       printf("max is not found!");
			       else
				       printf("max is %d",temp->info);
			       break;
			case 4:printf("\nEnter element for deletion:");
			       scanf("%d", &x);
			       t=delete(t,x);
			       break;
			case 5:printf("\nEnter element to search:");
			       scanf("%d", &x);
			       temp=search(t,x);
			       if(temp==NULL)
			       {
				       printf("%d is not found!",x);
			       }
			       else
				       printf("%d is found!",temp->info);
			       break;
			case 6:if(t==NULL)
			       {
				       printf("\nBST is empty!");
			       }
			       else
				       preorder(t);
			       break;
			case 7:if(t==NULL)
			       {
				       printf("\nBST is empty!");
			       }
			       else
				       inorder(t);
			       break;
			case 8:if(t==NULL)
			       {
				       printf("\nBST is empty!");
			       }
			       else
				       postorder(t);
			       break;
			case 9:break;
			default:printf("\nWrong Choice!");
		}
	}
	return 0;
}
bstnode insert(bstnode t,int x)
{
	if(t==NULL)
	{
		t=(bstnode)malloc(sizeof(struct node));
		if(t==NULL)
		{
			printf("\nOut of memory!");
			return;
		}
		t->info=x;
		t->left=NULL;
		t->right=NULL;
	}
	else
	{
		if(x<t->info)
			t->left=insert(t->left,x);
		else
		{
			if(x>t->info)
				t->right=insert(t->right,x);
		}
	}
	return t;
}
bstnode findmin(bstnode t)
{
	if(t==NULL)
		return NULL;
	else
	{
		if(t->left==NULL)
			return t;
		else
			return findmin(t->left);
	}
}
bstnode findmax(bstnode t)
{
	if(t==NULL)
		return NULL;
	else
	{
		if(t->right==NULL)
			return t;
		else
			return findmax(t->right);
	}
}
bstnode search(bstnode t,int x)
{
	if(t==NULL)
		return;
	if(x<t->info)
		return search(t->left,x);
	else
	{
		if(x>t->info)
			return search(t->right,x);
		else
			return t;
	}
}
bstnode delete(bstnode t,int x)
{
	bstnode temp;
	if(t==NULL)
		printf("%d is not found",x);
	else
	{
		if(x<t->info)
			t->left=delete(t->left,x);
		else
		{
			if(x>t->info)
				t->right=delete(t->right,x);
			else
			{
				if(t->left && t->right)
				{
					temp=findmin(t->right);
					t->info=temp->info;
					t->right=delete(t->right,t->info);
				}
				else
				{
					temp=t;
					if(t->left==NULL)
						t=t->right;
					else
					{
						if(t->right==NULL)
							t=t->left;
					}
					free(temp);
				}
			}
		}
	}
	return t;
}
void preorder(bstnode t)
{
	if(t!=NULL)
	{
		printf("%d\t",t->info);
		preorder(t->left);
		preorder(t->right);
		return;
	}
}
void inorder(bstnode t)
{
	if(t!=NULL)
	{
		inorder(t->left);
		printf("%d\t",t->info);
		inorder(t->right);
		return;
	}
}
void postorder(bstnode t)
{
	if(t!=NULL)
	{
		postorder(t->left);
		postorder(t->right);
		printf("%d\t",t->info);
		return;
	}
}
