#ifdef _UNICODE /* This declaration had to be added. */
#define _memtchr wmemchr
#else
#define _memtchr memchr
#endif

#define MAX_OPTIONS 20
#define min(a, b) (((a) < (b)) ? (a) : (b))

DWORD Options (int, LPCTSTR *, LPCTSTR, ...);
VOID ReportError (LPCTSTR, DWORD, BOOL);
ULONGLONG DiffFileTime(FILETIME *ft1, FILETIME *ft2);
