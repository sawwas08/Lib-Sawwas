#pragma once
#ifndef LOGUTIL_H
#define LOGUTIL_H
#include "../global.h"

namespace logger {
	/// <summary>
	/// Log utf-16 text to an AllocConsole(); invoked console. Contains an overload that accepts narrow strings.
	/// </summary>
	/// <param name="msg">- narrow or wide string</param>
	void LogW(const wchar_t* msg);
	/// <summary>
	/// Log utf-8 text to an AllocConsole(); invoked console. Contains an overload that accepts narrow strings.
	/// </summary>
	/// <param name="msg">- narrow or wide string</param>
	void LogW(const char* msg);

	/// <summary>
	/// Log 16-bit unicode errors to an AllocConsole(); invoked console. Contains an overload that accepts narrow strings.
	/// </summary>
	/// <param name="msg">- narrow or wide string</param>
	void LogErrorW(const wchar_t* msg);
	void LogErrorW(const char* msg);

	/// <summary>
	/// Log 16-bit unicode warnings to an AllocConsole(); invoked console. Contains an overload that accepts narrow strings.
	/// </summary>
	/// <param name="msg">- narrow or wide string</param>
	void LogWarningW(const wchar_t* msg);
	void LogWarningW(const char* msg);

	int initFileLogger();
	int setLogPtr(const char* value);

	extern char* logName_ptr;
	extern char* logPath_ptr;

}

#endif