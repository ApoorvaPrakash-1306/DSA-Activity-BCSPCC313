
#include <stdio.h>
#include <stdlib.h>

struct node
{
    int data, npl;
    struct node *left, *right;
};

struct node* merge(struct node *a, struct node *b)
{
    if (a == NULL)
        return b;

    if (b == NULL)
        return a;

    if (a->data > b->data)
    {
        struct node *temp = a;
        a = b;
        b = temp;
    }

    a->right = merge(a->right, b);

    int leftNpl = (a->left == NULL) ? -1 : a->left->npl;
    int rightNpl = (a->right == NULL) ? -1 : a->right->npl;

    if (leftNpl < rightNpl)
    {
        struct node *temp = a->left;
        a->left = a->right;
        a->right = temp;
    }

    if (a->right == NULL)
        a->npl = 0;
    else
        a->npl = a->right->npl + 1;

    return a;
}

struct node* insert(struct node *root, int value)
{
    struct node *temp = (struct node*)malloc(sizeof(struct node));

    temp->data = value;
    temp->npl = 0;
    temp->left = NULL;
    temp->right = NULL;

    return merge(root, temp);
}

struct node* deleteMin(struct node *root)
{
    if (root == NULL)
    {
        printf("Tree is empty\n");
        return NULL;
    }

    struct node *temp = root;
    printf("Deleted minimum: %d\n", root->data);

    root = merge(root->left, root->right);
    free(temp);

    return root;
}

void display(struct node *root)
{
    if (root != NULL)
    {
        printf("%d ", root->data);
        display(root->left);
        display(root->right);
    }
}

int main()
{
    struct node *root = NULL;

    root = insert(root, 30);
    root = insert(root, 10);
    root = insert(root, 20);
    root = insert(root, 5);

    root = deleteMin(root);

    printf("Leftist Tree after deletion: ");
    display(root);

    return 0;
}
