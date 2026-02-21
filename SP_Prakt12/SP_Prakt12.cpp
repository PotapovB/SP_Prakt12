// SP_Prakt12.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include <iostream>
#include <Windows.h>
#include <random>
#include <conio.h>

//#define TURBO_MODE
#ifdef TURBO_MODE
const int MAX_IDLE_TIME_SECONDS = 300;
const int PRINTER_SLEEPTIME_MOD = 500;
const int PRINTER_WAIT_TIME_MILLISECONDS = 5000;
#else
const int MAX_IDLE_TIME_SECONDS = 600;
const int PRINTER_SLEEPTIME_MOD = 1000;
const int PRINTER_WAIT_TIME_MILLISECONDS = 10000;
#endif

using namespace std;

DWORD WINAPI Printer() {
	cout << "Печать..." << endl;

	random_device rd;
	mt19937 gen(rd());
	uniform_int_distribution<> dist(5, 15);

	int sleeptime = dist(gen) * PRINTER_SLEEPTIME_MOD;

	Sleep(sleeptime);
	return 0;
}

int main()
{
	setlocale(LC_ALL, "ru-RU");

	HANDLE hMutex;
	hMutex = CreateMutex(NULL, FALSE, L"printer_mutex");
	if (hMutex == NULL) {
		return GetLastError();
	}

	int idle_time = 0;
	while (idle_time <= MAX_IDLE_TIME_SECONDS) {
		cout << "Ждет..." << endl;

		if (WaitForSingleObject(hMutex, 0) == WAIT_TIMEOUT) {
			idle_time = 0;
			system("cls");

			HANDLE hThread;
			DWORD IDThread;

			WaitForSingleObject(hMutex, INFINITE);

			hThread = CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)Printer, NULL, NULL, &IDThread);
			if (hThread == NULL)
				return GetLastError();

			if (WaitForSingleObject(hThread, PRINTER_WAIT_TIME_MILLISECONDS) == WAIT_OBJECT_0) {
				system("cls");
				cout << "Готово" << endl;
			}
			else {
				system("cls");
				cout << "Ошибка печати" << endl;
			}
			CloseHandle(hThread);

		}
		else {
			idle_time++;
		}
		ReleaseMutex(hMutex);
		Sleep(1000);
		system("cls");
	}
	CloseHandle(hMutex);
	cout << "Принтер отключился" << endl;
	_getch();
}
