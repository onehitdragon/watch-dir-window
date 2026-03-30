#include "Everything.h"

FileEventQueue* feq_create(){
    FileEventQueue* q = (FileEventQueue*)malloc(sizeof(FileEventQueue));
    q->front = 0;
    q->rear = -1;
    q->size = 0;
    return q;
}
void feq_free(FileEventQueue* q){
    free(q);
}
BOOL feq_isFull(FileEventQueue* q){
    return q->size == MAX_QUEUE;
}
BOOL feq_isEmpty(FileEventQueue* q){
    return q->size == 0;
}
void feq_add(FileEventQueue* q, FileEvent fileEvent){
    if(feq_isFull(q)){
        ReportError(_T("FileEventQueue is full"), 1, FALSE);
    }

    q->rear = (q->rear + 1) % MAX_QUEUE;
    q->data[q->rear] = fileEvent;

    q->size++;
}
BOOL feq_remove(FileEventQueue* q, FileEvent* out){
    if(feq_isEmpty(q)) return FALSE;

    if(out != NULL) *out = q->data[q->front];
    q->front = (q->front + 1) % MAX_QUEUE;

    q->size--;
    return TRUE;
}
void feq_print(FileEventQueue* q){
    int i;
    int front = q->front;
    for(i = 0; i < q->size; i++){
        // todo: print
        front = (front + 1) % MAX_QUEUE;
    }
    printf("\n");
}
