#include "Everything.h"
#define BUF_SIZE 0x200

static VOID CatFile(HANDLE, HANDLE);
int _tmain(int argc, LPCTSTR argv[]){
    HANDLE hInFile, hStdIn = GetStdHandle(STD_INPUT_HANDLE);
    HANDLE hStdOut = GetStdHandle(STD_OUTPUT_HANDLE);
    BOOL dashS;
    int iArg, iFirstFile = Options(argc, argv, _T("s"), &dashS, NULL);

    if(iFirstFile == argc){
        CatFile(hStdIn, hStdOut);
        return 0;
    }

    for(iArg = iFirstFile; iArg < argc; iArg++){
        hInFile = CreateFile(argv[iArg], GENERIC_READ, 0, NULL, OPEN_EXISTING,
            FILE_ATTRIBUTE_NORMAL, NULL);
        if(hInFile == INVALID_HANDLE_VALUE){
            if(!dashS) ReportError(_T("File does exist"), 0, TRUE);
        }
        else{
            CatFile(hInFile, hStdOut);
            if(GetLastError() != 0 && !dashS) ReportError(_T("Cat error"), 0, TRUE);
            CloseHandle(hInFile);
        }
    }

    return 0;
}
static VOID CatFile(HANDLE hIn, HANDLE hOut){
    DWORD nIn, nOut;
    BYTE buffer[BUF_SIZE];
    while(TRUE){
        if(!ReadFile(hIn, buffer, BUF_SIZE, &nIn, NULL)){
            break;
        }
        if(nIn == 0) break;
        if(!WriteFile(hOut, buffer, nIn, &nOut, NULL)){
            break;
        }
    }
}
