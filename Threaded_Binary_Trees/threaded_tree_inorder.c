
#include <stdio.h>
#include <stdlib.h>

struct node
{
    int data;
    struct node *left, *right;
    int lthread, rthread;
};

struct node* create(int value)
{
    struct node *newnode;

    newnode = (struct node*)malloc(sizeof(struct node));
    newnode->data = value;
    newnode->left = NULL;
    newnode->right = NULL;
    newnode->lthread = 1;
    newnode->rthread = 1;

    return newnode;
}

void insert(struct node **root, int value)
{
    struct node *parent = NULL;
    struct node *ptr = *root;

    while (ptr != NULL)
    {
        parent = ptr;

        if (value < ptr->data)
        {
            if (ptr->lthread == 0)
                ptr = ptr->left;
            else
                break;
        }
        else
        {
            if (ptr->rthread == 0)
                ptr = ptr->right;
            else
                break;
        }
    }

    struct node *temp = create(value);

    if (parent == NULL)
        *root = temp;
    else if (value < parent->data)
    {
        temp->left = parent->left;
        temp->right = parent;
        parent->left = temp;
        parent->lthread = 0;
    }
    else
    {
        temp->right = parent->right;
        temp->left = parent;
        parent->right = temp;
        parent->rthread = 0;
    }
}

void inorder(struct node *root)
{
    struct node *ptr = root;

    if (ptr == NULL)
        return;

    while (ptr->lthread == 0)
        ptr = ptr->left;

    while (ptr != NULL)
    {
        printf("%d ", ptr->data);

        if (ptr->rthread == 1)
            ptr = ptr->right;
        else
        {
            ptr = ptr->right;

            while (ptr->lthread == 0)
                ptr = ptr->left;
        }
    }
}

int main()
{
    struct node *root = NULL;

    insert(&root, 20);
    insert(&root, 10);
    insert(&root, 30);
    insert(&root, 5);
    insert(&root, 15);

    printf("Inorder Traversal: ");
    inorder(root);

    return 0;
}
