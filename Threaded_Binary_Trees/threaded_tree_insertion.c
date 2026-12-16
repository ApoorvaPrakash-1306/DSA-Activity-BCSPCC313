
#include <stdio.h>
#include <stdlib.h>

struct node
{
    int data;
    struct node *left, *right;
    int lthread, rthread;
};

struct node* insert(struct node *root, int value)
{
    struct node *parent = NULL;
    struct node *ptr = root;

    while (ptr != NULL)
    {
        if (value == ptr->data)
        {
            printf("Duplicate value not allowed\n");
            return root;
        }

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

    struct node *temp = (struct node*)malloc(sizeof(struct node));
    temp->data = value;
    temp->lthread = 1;
    temp->rthread = 1;

    if (parent == NULL)
    {
        temp->left = NULL;
        temp->right = NULL;
        root = temp;
    }
    else if (value < parent->data)
    {
        temp->left = parent->left;
        temp->right = parent;
        parent->lthread = 0;
        parent->left = temp;
    }
    else
    {
        temp->left = parent;
        temp->right = parent->right;
        parent->rthread = 0;
        parent->right = temp;
    }

    return root;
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
            while (ptr != NULL && ptr->lthread == 0)
                ptr = ptr->left;
        }
    }
}

int main()
{
    struct node *root = NULL;

    root = insert(root, 20);
    root = insert(root, 10);
    root = insert(root, 30);
    root = insert(root, 5);
    root = insert(root, 15);

    printf("Inorder Traversal: ");
    inorder(root);

    return 0;
}
