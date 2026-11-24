#include <stdio.h>
#include <stdlib.h>
typedef enum{
    QUEUE_OK,
    QUEUE_EMPTY,
    QUEUE_MEMORY_ERROR,
    QUEUE_INVALID_CAPACITY
} QueueStatus;

typedef struct 
{
    int *data;
    int front;
    int rear;
    int size;
    int capacity;
} QueueUsingArray;

QueueStatus initQueue(QueueUsingArray *queue,int capacity){

    if(capacity <= 0){
        return QUEUE_INVALID_CAPACITY;
    }

    queue->data = malloc(capacity * sizeof(int));

    if(queue->data == NULL){
        return QUEUE_MEMORY_ERROR;
    }

    queue->front = -1;
    queue->rear = -1;
    queue->size = 0;
    queue->capacity = capacity;

    return QUEUE_OK;
}

int sizeQueue(QueueUsingArray *queue){
    return queue->size;
}

int isEmptyQueue(QueueUsingArray *queue){
    return queue->size == 0;
}

QueueStatus doubleCapacity(QueueUsingArray *queue){
    int newCapacity = queue->capacity * 2;
    int *newData = malloc(newCapacity * sizeof(int));

    if(newData == NULL){
        return QUEUE_MEMORY_ERROR;
    }

    // Copy elements in their FIFO order
    for(int i=0 ; i < queue->size; i++){
        int index = (queue->front + i) % queue->capacity;
        newData[i] = queue->data[index];
    }

    free(queue->data);

    queue->data = newData;
    queue->front = 0;
    queue->rear = queue->size - 1;
    queue->capacity = newCapacity;

    return QUEUE_OK;
}

QueueStatus enqueue(QueueUsingArray *queue, int element){
    if(queue->size == queue->capacity){
        QueueStatus status = doubleCapacity(queue);

        if(status != QUEUE_OK){
            return status;
        }
    }

    if(queue->size == 0){
        queue->front = 0;
    }

    queue->rear = (queue->rear + 1) % queue->capacity;
    queue->data[queue->rear] = element;
    queue->size++;
    return QUEUE_OK;
}

QueueStatus frontQueue(QueueUsingArray *queue, int *result){
    if(queue->size == 0){
        return QUEUE_EMPTY;
    }

    *result = queue->data[queue->front];
    return QUEUE_OK;
}

QueueStatus dequeue(QueueUsingArray *queue, int *result){
    if(queue->size == 0){
        return QUEUE_EMPTY;
    }

    *result = queue->data[queue->front];

    queue->front = (queue->front + 1) % queue->capacity;
    queue->size--;

    if(queue->size == 0){
        queue->front = -1;
        queue->rear = -1;
    }

    return QUEUE_OK;
}

void printQueue(QueueUsingArray *queue){
    if(queue->size == 0){
        printf("Queue is empty\n");
        return;
    }

    printf("Queue elements: ");

    for(int i=0;i<queue->size;i++){
        int index = (queue->front + i) % queue->capacity;
        printf("%d ",queue->data[index]);
    }
    printf("\n");
}

void destroyQueue(QueueUsingArray *queue){
    free(queue->data);

    queue->data = NULL;
    queue->front = -1;
    queue->rear = -1;
    queue->size = 0;
    queue->capacity = 0;
}

int main(void)
{
    QueueUsingArray queue;
    if(initQueue(&queue,5) != QUEUE_OK){
        printf("Queue initialization failed \n");
        return 1;
    }

    // enqueue elements
    for(int i=1;i<=5;i++){
        if(enqueue(&queue,i) != QUEUE_OK){
            printf("enqueue failed \n");
            destroyQueue(&queue);
            return 1;
        }
    }

    printQueue(&queue);

    // dequeue two elements
    int result;

    dequeue(&queue,&result);
    printf("Dequeued : %d\n",result);

    dequeue(&queue,&result);
    printf("Dequeued : %d\n",result);

    printQueue(&queue);

    // These insertions use the circular positions
    enqueue(&queue,6);
    enqueue(&queue,7);

    printQueue(&queue);

    // queue is full again, so capacity doubles
    enqueue(&queue,8);

    printf("capacity after resizing is : %d\n",queue.capacity);

    printQueue(&queue);

    // check front
    if(frontQueue(&queue,&result) == QUEUE_OK){
        printf("Front element: %d\n",result);
    }

    // Dequeue all elements
    printf("\n Removing all elements:\n");

    while(!isEmptyQueue(&queue)){
        dequeue(&queue,&result);
        printf("%d\n",result);
    }

    printf("is queue empty? %s\n", isEmptyQueue(&queue) ? "true" : "false");

    destroyQueue(&queue);

    return 0;
}