#include <stdio.h>
#include <stdlib.h>
typedef struct Node {
    int data;
    struct Node *next;
} Node;

typedef struct Queue{
    Node *front;
    Node *rear;
    int size;
}Queue;

void initQueue(Queue *queue){
    queue->front = NULL;
    queue->rear = NULL;
    queue->size = 0;
}

int sizeQueue(Queue *queue){
    return queue->size;
}

int isEmpty(Queue *queue){
    return queue->size == 0;
}

void enqueue(Queue *queue,int elem){
    Node *newNode = malloc(sizeof(Node));

    if(newNode == NULL){
        printf("Memory allocation failed. \n");
        return;
    }

    newNode->data = elem;
    newNode->next = NULL;
    queue->size++;

    if(queue->rear == NULL){
        queue->front = newNode;
        queue->rear = newNode;
    }else{
        queue->rear->next = newNode;
        queue->rear = newNode;
    }
}

int frontQueue(Queue *queue,int *result){
    if(isEmpty(queue)){
        return 0;
    }

    *result = queue->front->data;
    return 1;
}

int dequeue(Queue *queue, int *result){
    if(isEmpty(queue)){
        return 0;
    }

    Node *temp = queue->front;
    *result = temp->data;

    queue->front = queue->front->next;

    if(queue->front == NULL){
        queue->front = NULL;
        queue->rear = NULL;
    }

    queue->size--;
    free(temp);

    return 1;
}

void printQueue(Queue *queue){
    if(isEmpty(queue)){
        printf("Queue is empty\n");
        return;
    }

    Node *current = queue->front;

    printf("Queue elements: \n");

    while (current != NULL)
    {
        printf("%d ",current->data);
        current = current->next;
    }

    printf("\n");
    
}

void destroyQueue(Queue *queue){
    Node *current = queue->front;

    while (current != NULL)
    {
        Node *temp = current;
        current = current->next;
        free(temp);
    }

    queue->front = NULL;
    queue->rear = NULL;
    queue->size = 0;
}


int main(void)
{
    Queue queue;
    initQueue(&queue);

    enqueue(&queue,10);
    enqueue(&queue, 20);
    enqueue(&queue, 30);
    enqueue(&queue, 40);

    printQueue(&queue);
    printf("Size: %d\n", sizeQueue(&queue));

    int value;

    if(frontQueue(&queue,&value)){
        printf("Front element: %d\n",value);
    }

    if(dequeue(&queue,&value)){
        printf("Removed element: %d\n", value);
    }

    printQueue(&queue);
    printf("Size: %d\n", sizeQueue(&queue));

    destroyQueue(&queue);
    
    return 0;
}