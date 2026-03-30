#include "Everything.h"
#define BUF_SIZE 5120

FileEventQueue *feq;
CRITICAL_SECTION feq_cs;
HANDLE hEventWatchDir;

static unsigned int WINAPI WatchDir(void* arg);
static unsigned int WINAPI FileNotifier(void* arg);
int _tmain(int argc, LPTSTR argv[]){
    HANDLE hDir;
    HANDLE hThead;

    if(argc != 2){
        ReportError(_T("Usage: test inFolder"), 1, FALSE);
    }

    hDir = CreateFile(
        argv[1],
        FILE_LIST_DIRECTORY,
        FILE_SHARE_WRITE | FILE_SHARE_READ | FILE_SHARE_DELETE,
        NULL,
        OPEN_EXISTING,
        FILE_FLAG_BACKUP_SEMANTICS,
        NULL
    );
    if(hDir == INVALID_HANDLE_VALUE){
        ReportError(_T("Error while opening folder"), 2, TRUE);
    }

    feq = feq_create();
    InitializeCriticalSection(&feq_cs);
    hEventWatchDir = CreateEvent(NULL, FALSE, FALSE, NULL);

    _beginthreadex(NULL, 0, WatchDir, hDir, 0, NULL);
    hThead = (HANDLE)_beginthreadex(NULL, 0, FileNotifier, NULL, 0, NULL);

    WaitForSingleObject(hThead, INFINITE);

    CloseHandle(hDir);
    feq_free(feq);
    DeleteCriticalSection(&feq_cs);
    CloseHandle(hEventWatchDir);
    CloseHandle(hThead);
    return 0;
}
static unsigned int WINAPI WatchDir(void* arg){
    HANDLE hDir = (HANDLE)arg;
    BYTE buffer[BUF_SIZE];
    FILE_NOTIFY_INFORMATION *p;
    DWORD numBytes;
    DWORD fileNameLength;
    FileEvent fileEvent;

    _tprintf(_T("Start WatchDir thread\n"));
    while(TRUE){
        BOOL success = ReadDirectoryChangesW(
            hDir,
            buffer,
            BUF_SIZE,
            TRUE,
            FILE_NOTIFY_CHANGE_FILE_NAME | FILE_NOTIFY_CHANGE_DIR_NAME | FILE_NOTIFY_CHANGE_LAST_WRITE,
            &numBytes,
            NULL, NULL
        );
        if(!success){
            ReportError(_T("Error while listen"), 0, TRUE);
            break;
        }
        
        // _tprintf(_T("- Event bytesCount -----------: %d\n"), numBytes);
        p = (FILE_NOTIFY_INFORMATION*)buffer;
        // todo: numBytes <= 0
        while(numBytes > 0){
            fileEvent.action = p->Action;

            fileNameLength = p->FileNameLength / sizeof(WCHAR);
            fileNameLength = min(MAX_PATH, fileNameLength);
            wcsncpy(fileEvent.fileName, p->FileName, fileNameLength);
            fileEvent.fileName[fileNameLength] = L'\0';

            EnterCriticalSection(&feq_cs);
            feq_add(feq, fileEvent);
            LeaveCriticalSection(&feq_cs);

            SetEvent(hEventWatchDir);

            if(p->NextEntryOffset == 0) break;
            else p = (FILE_NOTIFY_INFORMATION*)((BYTE*)p + p->NextEntryOffset);
        }
    }

    CloseHandle(hDir);
    return 0;
}
static unsigned int WINAPI FileNotifier(void* arg){
    FileEvent fileEvent, fileEventPrev;
    FILETIME fileTime, fileTimePrev;
    ULONGLONG diffTime;

    GetSystemTimeAsFileTime(&fileTimePrev);

    while(TRUE){
        WaitForSingleObject(hEventWatchDir, INFINITE);

        while(!feq_isEmpty(feq)){
            EnterCriticalSection(&feq_cs);
            feq_remove(feq, &fileEvent);
            LeaveCriticalSection(&feq_cs);

            GetSystemTimeAsFileTime(&fileTime);
            diffTime = DiffFileTime(&fileTimePrev, &fileTime) / 10000;
            fileTimePrev = fileTime;

            if(
                wcscmp(fileEventPrev.fileName, fileEvent.fileName) == 0
                &&
                fileEventPrev.action == fileEvent.action
                &&
                diffTime < 100
            ){
                continue;
            }
            fileEventPrev = fileEvent;

            wprintf(L"File: %ls %ld ", fileEvent.fileName, diffTime);
            if(fileEvent.action == FILE_ACTION_ADDED){
                _tprintf(_T("FILE_ACTION_ADDED\n"));
            }
            if(fileEvent.action == FILE_ACTION_REMOVED){
                _tprintf(_T("FILE_ACTION_REMOVED\n"));
            }
            if(fileEvent.action == FILE_ACTION_MODIFIED){
                _tprintf(_T("FILE_ACTION_MODIFIED\n"));
            }
            if(fileEvent.action == FILE_ACTION_RENAMED_OLD_NAME){
                _tprintf(_T("FILE_ACTION_RENAMED_OLD_NAME\n"));
            }
            if(fileEvent.action == FILE_ACTION_RENAMED_NEW_NAME){
                _tprintf(_T("FILE_ACTION_RENAMED_NEW_NAME\n"));
            }
        }
    }

    return 0;
}
