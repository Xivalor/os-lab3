// program.cpp: определяет точку входа для приложения.
//

#include "program.h"

using namespace std;

const int MAX_SIZE = 1000;

int n;
int arr[MAX_SIZE]{};
int marked = 0;
HANDLE hMarkerEvent;
HANDLE hOutEvents[MAX_SIZE]{};
HANDLE hExitEvents[MAX_SIZE]{};
HANDLE hResumeEvents[MAX_SIZE]{};
CRITICAL_SECTION cs;

DWORD WINAPI marker(LPVOID lpParam)
{
	WaitForSingleObject(hMarkerEvent, INFINITE);
	HANDLE hThreadEvents[2];
	int i = (int)lpParam;
	hThreadEvents[0] = hResumeEvents[i];
	hThreadEvents[1] = hExitEvents[i];
	srand(i);
	int k = 0;
	while (true)
	{
		int idx = rand() % n;
		EnterCriticalSection(&cs);
		if (arr[idx] == 0 && marked != n)
		{
			Sleep(5);
			arr[idx] = i + 1;
			Sleep(5);
			++k;
			++marked;
			LeaveCriticalSection(&cs);
		}
		else
		{
			cout << "Thread number: " << i + 1 << ". ";
			cout << "Marked elements: " << k << ". ";
			cout << "Can't mark element: " << idx << ".\n";
			LeaveCriticalSection(&cs);
			SetEvent(hOutEvents[i]);
			DWORD dwResult = WaitForMultipleObjects(2, hThreadEvents, FALSE, INFINITE);
			EnterCriticalSection(&cs);
			if (dwResult == WAIT_OBJECT_0 + 1)
			{
				for (int j = 0; j < n; ++j)
				{
					if (arr[j] == i + 1)
					{
						arr[j] = 0;
						--marked;
					}
				}
				//cout << "Thread " << i + 1 << " ended.\n";
				LeaveCriticalSection(&cs);
				break;
			}
			else
			{
				ResetEvent(hOutEvents[i]);
				//cout << "Thread " << i + 1 << " resumed.\n";
				LeaveCriticalSection(&cs);
			}
		}
	}
	SetEvent(hOutEvents[i]);
	return 0;
}

#ifndef UNIT_TESTING

int main()
{
	HANDLE hThreads[MAX_SIZE];
	DWORD IDThreads[MAX_SIZE];
	bool endedHandles[MAX_SIZE]{};

	hMarkerEvent = CreateEvent(NULL, TRUE, FALSE, NULL);
	if (hMarkerEvent == NULL)
	{
		return GetLastError();
	}
	InitializeCriticalSection(&cs);

	int amount;
	
	cout << "Enter array size: ";
	cin >> n;
	cout << "Enter markers amount: ";
	cin >> amount;

	for (int i = 0; i < amount; ++i)
	{
		hOutEvents[i] = CreateEvent(NULL, TRUE, FALSE, NULL);
		if (hOutEvents[i] == NULL)
		{
			return GetLastError();
		}
		hResumeEvents[i] = CreateEvent(NULL, FALSE, FALSE, NULL);
		if (hResumeEvents[i] == NULL)
		{
			return GetLastError();
		}
		hExitEvents[i] = CreateEvent(NULL, TRUE, FALSE, NULL);
		if (hExitEvents[i] == NULL)
		{
			return GetLastError();
		}
		hThreads[i] = CreateThread(NULL, 0, marker, (void*)i, 0, &IDThreads[i]);
		if (hThreads[i] == NULL)
		{
			return GetLastError();
		}
	}


	for (int i = 0; i < amount; ++i)
	{
		SetEvent(hMarkerEvent);
		//cout << "Current iteration " << i << '\n';
		WaitForMultipleObjects(amount, hOutEvents, TRUE, INFINITE);
		ResetEvent(hMarkerEvent);
		Sleep(5);
		cout << "Array elements:\n";
		EnterCriticalSection(&cs);
		for (int j = 0; j < n; ++j)
		{
			cout << arr[j] << ' ';
		}
		LeaveCriticalSection(&cs);
		cout << '\n';

		int endIdx;

		while (true)
		{
			cout << "Enter thread idx to end: ";
			cin >> endIdx;
			--endIdx;
			if (endedHandles[endIdx] == false && endIdx < amount && endIdx >= 0)
			{
				endedHandles[endIdx] = true;
				break;
			}
			cout << "This thread already ended or not exists.\n";
		}

		SetEvent(hExitEvents[endIdx]);
		WaitForSingleObject(hOutEvents[endIdx], INFINITE);
		Sleep(5);

		EnterCriticalSection(&cs);
		for (int j = 0; j < n; ++j)
		{
			cout << arr[j] << ' ';
		}
		LeaveCriticalSection(&cs);
		cout << '\n';
		
		for (int j = 0; j < amount; ++j)
		{
			if (j != endIdx)
			{
				SetEvent(hResumeEvents[j]);
			}
		}
		
	}

	cout << "All threads have ended.\n";

	CloseHandle(hMarkerEvent);

	for (int i = 0; i < amount; ++i)
	{
		CloseHandle(hThreads[i]);
		CloseHandle(hOutEvents[i]);
		CloseHandle(hExitEvents[i]);
		CloseHandle(hResumeEvents[i]);
	}

	DeleteCriticalSection(&cs);
	return 0;
}
#endif