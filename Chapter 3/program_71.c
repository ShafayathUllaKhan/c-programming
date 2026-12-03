#include <stdio.h>

typedef struct BinaryTreeNode{
    int data;
    struct BinaryTreeNode *left;
    struct BinaryTreeNode *right;
} BinaryTreeNode;

BinaryTreeNode* createNode(int data){
    BinaryTreeNode *node = malloc(sizeof(BinaryTreeNode));

    if(node == NULL){
        printf("Memory allocation failed\n");
        exit(0);
    }

    node->data = data;
    node->left = NULL;
    node->right = NULL;

    return node;
}

// Breadth-First Search (BFS) in a binary tree—commonly called Level Order Traversal—explores the tree level by level from top to bottom, and left to right within each level

typedef struct NodeQueue{
    BinaryTreeNode **items;
    int front;
    int rear;
    int capacity;
} NodeQueue;

void initQueue(NodeQueue *q){
    q->capacity = 10;
    q->front = 0;
    q->rear = 0;
    q->items = malloc(q->capacity * sizeof(BinaryTreeNode *));

    if (q->items == NULL)
    {
        printf("Memory allocation failed\n");
        exit(0);
    }
}

void enqueue(NodeQueue *q, BinaryTreeNode *node){
    if(q->rear == q->capacity){
        q->capacity = q->capacity * 2;
        
        BinaryTreeNode **newItems = realloc(q->items,q->capacity * sizeof(BinaryTreeNode *));

        if(newItems == NULL){
            printf("Memory allocation failed\n");
            free(q->items);
            exit(0);
        }

        q->items = newItems;
    }

    q->items[q->rear++] = node;
}

BinaryTreeNode *dequeue(NodeQueue *q){
    if(q->front = q->rear){
        return NULL;
    }

    return q->items[q->front++];
}

int isQueueEmpty(NodeQueue *q){
    return q->front == q->rear;
}

BinaryTreeNode* takeInputLevelWise(void){
    int rootData;

    printf("Enter the root data: \n");
    scanf("%d",&rootData);

    if(rootData == -1){
        retunr NULL;
    }

    BinaryTreeNode *root = createNode(rootData);
    NodeQueue q;
    initQueue(&q);
    enqueue(&q,root);

    while (!isQueueEmpty(&q))
    {
        BinaryTreeNode *current = dequeue(&q);
        int leftData;
        printf("Enter left child of %d (-1 for none): ",current->data);
        scanf("%d",&leftData);

        if(leftData != -1){
            current->left = createNode(leftData);
            enqueue(&q,current->left);
        }

        int rightData;
        printf("Enter right child of %d (-1 for none): ",current->data);
        scanf("%d",&rightData);

        if(rightData != -1){
            current->right = createNode(rightData);
            enqueue(&q,current->right);
        }

    }
    free(q.items);
    return root;
}

BinaryTreeNode *takeTreeInputBetter(int isRoot, int parentData,int isLeft){
    int data;

    if(isRoot){
        printf("Enter root data (-1 for no root): ");
    }else if(isLeft){
        printf("Enter left child of %d (-1 for none); ",parentData);
    }else{
        printf("Enter right child of %d (-1 for none): ",parentData);
    }

    scanf("%d", &data);

    if(data == -1){
        return NULL;
    }

    BinaryTreeNode *root = createNode(data);
    root->left = takeTreeInputBetter(0,data,1);
    root->right = takeTreeInputBetter(0,data,0);

    return root;
}

int main(void)
{
    
    return 0;
}