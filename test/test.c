#include "Everything.h"

static unsigned WINAPI ThFunc(void* arg){
    int i;
    int size = *((int*)arg);
    for(i = 0; i < size; i++){
        printf("Th%d at: %d\n", size, i);
    }
    return 0;
}
int _tmain(int argc, LPCTSTR argv[]){
    HANDLE inFile;
    HANDLE hThreads[2];
    int n = 100;
    int m = 200;

    

    inFile = CreateFile(argv[1], GENERIC_READ | GENERIC_WRITE, 0, NULL, OPEN_ALWAYS,
        FILE_ATTRIBUTE_NORMAL, NULL);
    if(inFile == INVALID_HANDLE_VALUE){
        ReportError(_T("Error while open file"), 1, TRUE);
    }

    hThreads[0] = (HANDLE)_beginthreadex(NULL, 0, ThFunc, &n, 0, NULL);
    hThreads[1] = (HANDLE)_beginthreadex(NULL, 0, ThFunc, &m, 0, NULL);

    WaitForMultipleObjects(2, hThreads, TRUE, INFINITE);
    CloseHandle(hThreads[0]);
    CloseHandle(hThreads[1]);

    printf("end program\n");
    return 0;
}
