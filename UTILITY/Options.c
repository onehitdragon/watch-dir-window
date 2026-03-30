#include "Everything.h"
#include <stdarg.h>

DWORD Options(int argc, LPCTSTR argv[], LPCTSTR OptStr, ...){
    /*
        flags(...) have to be BOOL pointer, require NULL at end.
        example: OptStr = "abc", &flagA, &flagB, &flagC
    */

    va_list pFlagList;
    va_start(pFlagList, OptStr);
    LPBOOL pFlag;
    int iFlag = 0;
    int iArg;
    
    while(
        (pFlag = va_arg(pFlagList, LPBOOL)) != NULL
        &&
        iFlag < (int)_tcslen(OptStr)
    ){
        *pFlag = FALSE;
        for(iArg = 1; iArg < argc && argv[iArg][0] == _T('-') && !(*pFlag); iArg++){
            TCHAR flag = OptStr[iFlag];
            *pFlag = _memtchr(argv[iArg], flag, _tcslen(argv[iArg])) != NULL;
        }
        iFlag++;
    }
    va_end(pFlagList);

    for(iArg = 1; iArg < argc && argv[iArg][0] == _T('-'); iArg++){};

    return iArg;
}
