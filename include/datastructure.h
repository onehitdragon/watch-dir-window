#define MAX_QUEUE 100

typedef struct _FileEvent{
    DWORD action;
    WCHAR fileName[MAX_PATH + 1];
} FileEvent;
typedef struct _FileEventQueue{
    int front;
    int rear;
    int size;
    FileEvent data[MAX_QUEUE];
} FileEventQueue;

FileEventQueue* feq_create();
void feq_free(FileEventQueue* q);
BOOL feq_isFull(FileEventQueue* q);
BOOL feq_isEmpty(FileEventQueue* q);
void feq_add(FileEventQueue* q, FileEvent fileEvent);
BOOL feq_remove(FileEventQueue* q, FileEvent* fileEvent);
void feq_print(FileEventQueue* q);
