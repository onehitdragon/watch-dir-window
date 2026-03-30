#include "Everything.h"

int _tmain(int argc, LPCTSTR argv[]){
    BOOL flags[MAX_OPTIONS];
    DWORD fileIndex;
    TCHAR currPath[MAX_PATH + 1];

    if(argc != 3){

    }

    fileIndex = Options(argc, argv, _T("lR"), &flags[0], &flags[1], NULL);
    GetCurrentDirectory(MAX_PATH, currPath);

    return 0;
}
