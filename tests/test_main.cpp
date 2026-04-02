#include <gtest/gtest.h>
#include "../program/program.h"

extern const int MAX_SIZE;
extern int n;
extern int arr[1000];
extern int marked;
extern CRITICAL_SECTION cs;

DWORD WINAPI marker(LPVOID lpParam);

extern HANDLE hMarkerEvent;
extern HANDLE hOutEvents[1000];
extern HANDLE hExitEvents[1000];
extern HANDLE hResumeEvents[1000];

TEST(MarkerThreadTests, ClearsArrayOnExit) {
    n = 10;
    marked = 0;
    InitializeCriticalSection(&cs);

    for (int i = 0; i < n; ++i) arr[i] = 0;

    hMarkerEvent = CreateEvent(NULL, TRUE, TRUE, NULL); 
    hOutEvents[0] = CreateEvent(NULL, TRUE, FALSE, NULL);
    hResumeEvents[0] = CreateEvent(NULL, FALSE, FALSE, NULL);
    hExitEvents[0] = CreateEvent(NULL, TRUE, FALSE, NULL);

    arr[0] = 1; arr[1] = 1;
    marked = 2;

    SetEvent(hExitEvents[0]);

    marker((LPVOID)0);

    EXPECT_EQ(marked, 0);
    EXPECT_EQ(arr[0], 0);
    EXPECT_EQ(arr[1], 0);

    CloseHandle(hMarkerEvent);
    CloseHandle(hOutEvents[0]);
    CloseHandle(hResumeEvents[0]);
    CloseHandle(hExitEvents[0]);
    DeleteCriticalSection(&cs);
}

TEST(GlobalStateTests, ArrayIsInitiallyZero) {
    bool all_zeros = true;
    for (int i = 0; i < 1000; ++i) {
        if (arr[i] != 0) {
            all_zeros = false;
            break;
        }
    }
    EXPECT_TRUE(all_zeros);
    EXPECT_EQ(marked, 0);
}

TEST(LogicTests, RandomIndexWithinBounds) {
    n = 5; 
    srand(0); 

    for (int i = 0; i < 100; ++i) {
        int idx = rand() % n;
        EXPECT_GE(idx, 0); 
        EXPECT_LT(idx, n); 
    }
}


