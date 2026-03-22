#include <chrono>
#include <format>
#include <iostream>
#include <windows.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Web.Syndication.h>
#include <string>
#include <locale>
#include <codecvt>
#include "log-util.h"
#include "../global.h"

using namespace winrt;
using namespace Windows::Foundation;
using namespace std;
using namespace std::chrono;


#define MAX_PATH_LENGTH 260 // A common maximum path length

/*
TODO:
add optional text file logger
rework usage of logger function calls
    make timestamp and status code optional
add crash handler utils
add setup function with parameters (NULL param for ex. date of )
*/
namespace logger {

    char* logName_ptr = NULL;
    char* logPath_ptr = NULL;

    int setLogPtr(const char* value) {
        size_t sizeOfValue = sizeof(value);
        size_t length = sizeOfValue + 1;
        logName_ptr = (char*)malloc(length * sizeof(char));
        if (logName_ptr == NULL) { return 1; }
        strcpy(logName_ptr, value);
        return 0;
    }

    int initFileLogger() {
        const auto now_utc = system_clock::now();
        string dateStr = std::format("{:%Y-%m-%d}", now_utc);
        FILE* fptr;
        string fileName = dateStr + ".txt";
        pGlobals::setCwdPtr(); // TODO: FIX THIS HACK PLEASE FOR THE LOVE OF GOD
        setLogPtr(fileName.c_str());

        fptr = fopen(logName_ptr, "w");
        if (fptr == NULL) { printf("The file is not opened."); return 1; } // checking if the file is created
        
        //printf("created log file called %s placed in %s, not because thats the global var but because the exe generating the file happens to be there.", logName_ptr, pGlobals::cwd_ptr);
        return 0;
    }
    
    void LogW(const wchar_t* msg) {
        HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
        const time_point<system_clock> now = system_clock::now();
        string timeNow = format("{:%H:%M:%S}", now);
        DWORD written;

        std::wstring wTimeNow(timeNow.begin(), timeNow.end());
        wstring final = L"<" + wTimeNow + L"> " + msg + L'\n';

        int len = final.length();
        WriteConsoleW(hOut, final.c_str(), len, &written, nullptr);
    }
    void LogW(const char* msg) {
        int size = MultiByteToWideChar(CP_UTF8, 0, msg, -1, nullptr, 0);
        std::wstring wstr(size, 0);
        MultiByteToWideChar(CP_UTF8, 0, msg, -1, &wstr[0], size);

        HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
        const time_point<system_clock> now = system_clock::now();
        string timeNow = format("{:%H:%M:%S}", now);
        DWORD written;

        std::wstring wTimeNow(timeNow.begin(), timeNow.end());
        wstring final = L"<" + wTimeNow + L"> " + wstr + L'\n';

        int len = final.length();
        WriteConsoleW(hOut, final.c_str(), len, &written, nullptr);
    }

    void LogErrorW(const wchar_t* msg) {
        HANDLE hErr = GetStdHandle(STD_ERROR_HANDLE);
        const time_point<system_clock> now = system_clock::now();
        string timeNow = format("{:%H:%M:%S}", now);
        DWORD written;

        CONSOLE_SCREEN_BUFFER_INFO csbi;
        GetConsoleScreenBufferInfo(hErr, &csbi);
        WORD oldAttr = csbi.wAttributes;
        SetConsoleTextAttribute(hErr, FOREGROUND_RED | FOREGROUND_INTENSITY);

        std::wstring wTimeNow(timeNow.begin(), timeNow.end());
        wstring final = L"<" + wTimeNow + L"> " + msg + L'\n';

        int len = final.length();
        WriteConsoleW(hErr, final.c_str(), len, &written, nullptr);

        SetConsoleTextAttribute(hErr, oldAttr);
    }

    void LogErrorW(const char* msg) {
        int size = MultiByteToWideChar(CP_UTF8, 0, msg, -1, nullptr, 0);
        std::wstring wstr(size, 0);
        MultiByteToWideChar(CP_UTF8, 0, msg, -1, &wstr[0], size);

        DWORD written;
        HANDLE hErr = GetStdHandle(STD_ERROR_HANDLE);
        const time_point<system_clock> now = system_clock::now();
        string timeNow = format("{:%H:%M:%S}", now);

        CONSOLE_SCREEN_BUFFER_INFO csbi;
        GetConsoleScreenBufferInfo(hErr, &csbi);
        WORD oldAttr = csbi.wAttributes;
        SetConsoleTextAttribute(hErr, FOREGROUND_RED | FOREGROUND_INTENSITY);

        std::wstring wTimeNow(timeNow.begin(), timeNow.end());
        wstring final = L"<" + wTimeNow + L"> " + wstr + L'\n';

        int len = final.length();
        WriteConsoleW(hErr, final.c_str(), len, &written, nullptr);

        SetConsoleTextAttribute(hErr, oldAttr);
    }

    void LogWarningW(const wchar_t* msg) {
        HANDLE hWarn = GetStdHandle(STD_OUTPUT_HANDLE);
        const time_point<system_clock> now = system_clock::now();
        string timeNow = format("{:%H:%M:%S}", now);
        DWORD written;

        CONSOLE_SCREEN_BUFFER_INFO csbi;
        GetConsoleScreenBufferInfo(hWarn, &csbi);
        WORD oldAttr = csbi.wAttributes;
        SetConsoleTextAttribute(hWarn, FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_INTENSITY);

        std::wstring wTimeNow(timeNow.begin(), timeNow.end());
        wstring final = L"<" + wTimeNow + L"> " + msg + L'\n';

        int len = final.length();
        WriteConsoleW(hWarn, final.c_str(), len, &written, nullptr);
        SetConsoleTextAttribute(hWarn, oldAttr);
    }

    void LogWarningW(const char* msg) {
        int size = MultiByteToWideChar(CP_UTF8, 0, msg, -1, nullptr, 0);
        std::wstring wstr(size, 0);
        MultiByteToWideChar(CP_UTF8, 0, msg, -1, &wstr[0], size);

        HANDLE hWarn = GetStdHandle(STD_OUTPUT_HANDLE);
        const time_point<system_clock> now = system_clock::now();
        string timeNow = format("{:%H:%M:%S}", now);
        DWORD written;

        CONSOLE_SCREEN_BUFFER_INFO csbi;
        GetConsoleScreenBufferInfo(hWarn, &csbi);
        WORD oldAttr = csbi.wAttributes;
        SetConsoleTextAttribute(hWarn, FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_INTENSITY);

        std::wstring wTimeNow(timeNow.begin(), timeNow.end());
        wstring final = L"<" + wTimeNow + L"> " + wstr + L'\n';

        int len = final.length();
        WriteConsoleW(hWarn, final.c_str(), len, &written, nullptr);
        SetConsoleTextAttribute(hWarn, oldAttr);
    }
}