#include "Everything.h"

int main(){
    FileEventQueue* feq = feq_create();

    FileEvent fileEvent= {1};
    feq_add(feq, fileEvent);
    fileEvent.type = 3;
    feq_add(feq, fileEvent);
    fileEvent.type = 5;
    feq_add(feq, fileEvent);
    fileEvent.type = 7;
    feq_add(feq, fileEvent);
    fileEvent.type = 9;
    feq_add(feq, fileEvent);
    feq_print(feq);

    feq_remove(feq, &fileEvent);
    printf("removed: %d\n", fileEvent.type);
    feq_print(feq);

    feq_remove(feq, &fileEvent);
    printf("removed: %d\n", fileEvent.type);
    feq_print(feq);

    fileEvent.type = 11;
    feq_add(feq, fileEvent);
    feq_print(feq);

    fileEvent.type = 111;
    feq_add(feq, fileEvent);
    feq_print(feq);

    feq_remove(feq, &fileEvent);
    printf("removed: %d\n", fileEvent.type);
    feq_print(feq);

    feq_remove(feq, &fileEvent);
    printf("removed: %d\n", fileEvent.type);
    feq_print(feq);

    feq_remove(feq, &fileEvent);
    printf("removed: %d\n", fileEvent.type);
    feq_print(feq);

    feq_remove(feq, &fileEvent);
    printf("removed: %d\n", fileEvent.type);
    feq_print(feq);

    feq_remove(feq, &fileEvent);
    printf("removed: %d\n", fileEvent.type);
    feq_print(feq);

    feq_remove(feq, &fileEvent);
    printf("removed: %d\n", fileEvent.type);
    feq_print(feq);

    feq_free(feq);
    return 0;
}
