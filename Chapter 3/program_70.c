#include <stdio.h>
#include <stdlib.h>

typedef struct TreeNode {
    int data;
    struct  TreeNode **children;
    int numChildren;
} TreeNode;

TreeNode *takeInput(void){
    printf("Enter the root data: ");

    int rootData;
    scanf("%d",&rootData);

    if(rootData == -1){
        return NULL;
    }

    TreeNode *root = malloc(sizeof(TreeNode));
    root->data = rootData;
    root->children = NULL;
    root->numChildren = 0;

    int capacity = 10;
    int front = 0;
    int rear = 0;

    TreeNode **pendingNodes = malloc(capacity * sizeof(TreeNode *));

    pendingNodes[rear++] = root;

    while(front < rear){
        TreeNode *current = pendingNodes[front++];
        printf("enter the number of children for %d: ",current->data);

        int numChild;
        scanf("%d", &numChild);

        current->numChildren = numChild;

        if(numChild > 0){
            current->children = malloc(numChild * sizeof(TreeNode *));
        }

        for(int i=0;i<numChild;i++){
            printf("Enter child %d data for %d: ",i,current->data);
            int childData;
            scanf("%d",&childData);

            TreeNode *child = malloc(sizeof(TreeNode));
            child->data = childData;
            child->children = NULL;
            child->numChildren = 0;

            current->children[i] = child;

            if(rear == capacity){
                capacity = capacity * 2;
                pendingNodes = realloc(pendingNodes,capacity * sizeof(TreeNode *));
            }

            pendingNodes[rear++] = child;
        }
    }

    free(pendingNodes);
    return root;
}

int numberOfNodes(TreeNode *root){
    if(root == NULL){
        return 0;
    }
    int count = 1;
    for (int i = 0; i < root->numChildren; i++)
    {
        count = count + numberOfNodes(root->children[i]);
    }
    return count;
}

void printTree(TreeNode *root){
    if(root == NULL){
        return;
    }

    printf("%d ",root->data);

    for (int i = 0; i < root->numChildren; i++)
    {
        printTree(root->children[i]);
    }
}

void printTreeBetter(TreeNode *root){
    if(root == NULL){
        return;
    }

    printf("%d : ",root->data);

    for (int i = 0; i < root->numChildren; i++)
    {
        printf("%d ",root->children[i]->data);
    }

    printf("\n");

    for (int i = 0; i < root->numChildren; i++)
    {
        printTreeBetter(root->children[i]);
    }
}

void freeTree(TreeNode *root){
    if(root == NULL){
        return;
    }

    for(int i=0;i<root->numChildren;i++){
        freeTree(root->children[i]);
    }

    free(root->children);
    free(root);
}

int main(void)
{
    TreeNode *root = takeInput();

    printTreeBetter(root);

    printf("Number of nodes: %d\n", numberOfNodes(root));
    freeTree(root);
    root = NULL;
    return 0;
}