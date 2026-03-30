#include "Everything.h"
#define STRING_SIZE 256

typedef struct _RECORD{
    DWORD referenceCount; // 0 that mean empty record
    SYSTEMTIME recordCreationTime;
    SYSTEMTIME recordLastReferenceTime;
    SYSTEMTIME recordUpdateTime;
    TCHAR dataString[STRING_SIZE];
} RECORD;

typedef struct _HEADER{
    DWORD numRecords;
    DWORD numNonEmptyRecords;
} HEADER;

int _tmain(int argc, LPCTSTR argv[]){
    HANDLE hFile;
    DWORD openOption, nXfer, recNo;
    HEADER header = {0, 0};
    OVERLAPPED ovZero = {0, 0, 0, 0, NULL}, ov = {0, 0, 0, 0, NULL};
    LARGE_INTEGER curPtr;
    TCHAR command, extra, string[STRING_SIZE];
    RECORD record;
    SYSTEMTIME currentTime;
    BOOL headerChange, recordChange;

    openOption = (argc <= 2 || (argc > 2 && atoi(argv[2]) <= 0)) ? OPEN_EXISTING : CREATE_ALWAYS;
    hFile = CreateFile(argv[1], GENERIC_READ | GENERIC_WRITE, 0, NULL, openOption,
        FILE_FLAG_RANDOM_ACCESS, NULL);
    if(hFile == INVALID_HANDLE_VALUE) ReportError(_T("file error"), 1, TRUE);

    if(argc > 2 && atoi(argv[2]) > 0){
        header.numRecords = atoi(argv[2]);
        WriteFile(hFile, &header, sizeof(HEADER), NULL, NULL);
        curPtr.QuadPart = sizeof(RECORD) * atoi(argv[2]) + sizeof(HEADER);
        SetFilePointerEx(hFile, curPtr, NULL, FILE_BEGIN);
        SetEndOfFile(hFile);
        CloseHandle(hFile);
        _tprintf(_T("Empty file with %d record created\n"), header.numRecords);
        return 0;
    }

    ReadFile(hFile, &header, sizeof(HEADER), &nXfer, NULL);
    _tprintf(_T("File %s contains %d non-empty records\n"), argv[1], header.numNonEmptyRecords);
    _tprintf(_T(" Total capacity: %d\n"), header.numRecords);

    while(TRUE){
        headerChange = FALSE;
        recordChange = FALSE;
        _tprintf(_T("Enter r(ead)/w(rite)/d(elete)/qu(it) Record#\n"));
        _tscanf(_T("%c%u%c"), &command, &recNo, &extra);
        if(command == 'q') break;
        if(recNo >= header.numRecords){
            _tprintf(_T("Record number is too large. Try again.\n"));
            continue;
        }
        curPtr.QuadPart = sizeof(RECORD) * recNo + sizeof(HEADER);
        ov.Offset = curPtr.LowPart;
        ov.OffsetHigh = curPtr.HighPart;
        ReadFile(hFile, &record, sizeof(RECORD), &nXfer, &ov);
        GetSystemTime(&currentTime);
        record.recordLastReferenceTime = currentTime;
        if(command == 'r' || command == 'd'){
            if(record.referenceCount == 0){
                _tprintf(_T("Record number %d is empty\n"), recNo);
                continue;
            }
            else{
                _tprintf(_T("Record Number %d. Reference Count: %d\n"), recNo, record.referenceCount);
                _tprintf(_T("Data: %s\n"), record.dataString);
                // todo: print time
            }
            if(command == 'd'){
                record.referenceCount = 0;
                header.numNonEmptyRecords--;
                headerChange = TRUE;
                recordChange = TRUE;
            }
        }
        else if(command == 'w'){
            _tprintf(_T("Enter new data string for the record.\n"));
            _fgetts(string, sizeof(string), stdin);
            string[_tcslen(string) - 1] = _T('\0');
            if(record.referenceCount == 0){
                record.recordCreationTime = currentTime;
                header.numNonEmptyRecords++;
                headerChange = TRUE;
            }
            strncpy(record.dataString, string, STRING_SIZE - 1);
            record.referenceCount++;
            record.recordUpdateTime = currentTime;
            recordChange = TRUE;
        }
        else{
            _tprintf(_T("Command must be r, d, w, q. Try again."));
            continue;
        }

        if(headerChange){
            printf("write header\n");
            WriteFile(hFile, &header, sizeof(HEADER), &nXfer, &ovZero);
            printf("end-write header\n");
        }
        if(recordChange){
            printf("write record\n");
            WriteFile(hFile, &record, sizeof(RECORD), &nXfer, &ov);
            printf("end-write record\n");
        }
    }

    _tprintf(_T("File %s contains %d non-empty records\n"), argv[1], header.numNonEmptyRecords);
    _tprintf(_T(" Total capacity: %d\n"), header.numRecords);
    CloseHandle(hFile);
    return 0;
}
