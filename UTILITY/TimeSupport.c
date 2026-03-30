#include "Everything.h"

ULONGLONG DiffFileTime(FILETIME *ft1, FILETIME *ft2){
    ULARGE_INTEGER u1, u2;
    u1.HighPart = ft1->dwHighDateTime;
    u1.LowPart = ft1->dwLowDateTime;
    u2.HighPart = ft2->dwHighDateTime;
    u2.LowPart = ft2->dwLowDateTime;

    return u2.QuadPart - u1.QuadPart;
}