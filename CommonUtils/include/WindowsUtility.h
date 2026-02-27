#ifndef __WINDOWS_UTILITY_H_
#define __WINDOWS_UTILITY_H_
#pragma GCC diagnostic ignored "-Wunused-function"

#include <windows.h>
#include <strsafe.h>
#include <commdlg.h>

#define _SIZEOF(N) (sizeof(N)/sizeof(N[0]))
#define _TEXTOUT(DC, X, Y, TEXT) TextOut(DC, X, Y, TEXT, lstrlen(TEXT));

namespace WindowsUtility
{
	static void GetWindowSize(HWND hWnd, PLONG Width, PLONG Height)
    {
		RECT crt;

		GetClientRect(hWnd, &crt);
		*Width = crt.right - crt.left;
		*Height = crt.bottom - crt.top;
	}

	static void SetWindowTitle(HWND hWnd, float FPS)
    {
		TCHAR str[128];
		StringCbPrintf(str, sizeof(str), TEXT("[%.4f fps]"), FPS);
		SetWindowText(hWnd, str);
	}

	static void CenterWindow(HWND hWnd)
    {
		RECT wrt, srt;
		LONG lWidth, lHeight;
		POINT NewPosition;

		GetWindowRect(hWnd, &wrt);
		GetWindowRect(GetDesktopWindow(), &srt);

		lWidth = wrt.right - wrt.left;
		lHeight = wrt.bottom - wrt.top;
		NewPosition.x = (srt.right - lWidth) / 2;
		NewPosition.y = (srt.bottom - lHeight) / 2;

		SetWindowPos(hWnd, NULL, NewPosition.x, NewPosition.y, lWidth, lHeight, SWP_NOZORDER);
	}

	static void Trace(LPCTSTR format, ...)
    {
		TCHAR Buffer[0x400];

		va_list Mark;
		va_start(Mark, format);

		StringCchPrintf(Buffer, _SIZEOF(Buffer), format, Mark);
		lstrcat(Buffer, L"\r\n");

		OutputDebugString(Buffer);
		va_end(Mark);
	}

	static void WriteLog(LPCTSTR format, ...)
    {
		va_list Mark;
		va_start(Mark, format);

		static int Count = 0;
		static TCHAR LogPath[MAX_PATH];

		GetCurrentDirectory(_SIZEOF(LogPath), LogPath);
		lstrcat(LogPath, L"\r\n");

		TCHAR lpszLog[0x400], lpszLog2[0x400];
		StringCchPrintf(lpszLog, _SIZEOF(lpszLog), format, Mark);

		HANDLE hFile = NULL;
		if (Count == 0) {
			hFile = CreateFile(LogPath, GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
		}
		else {
			hFile = CreateFile(LogPath, GENERIC_WRITE, 0, NULL, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
		}

		SYSTEMTIME st;
		GetLocalTime(&st);

		StringCchPrintf(lpszLog2, _SIZEOF(lpszLog2), TEXT("%06d - {%d : %d : %d : %d} %s\r\n"), Count++, st.wHour, st.wMinute, st.wSecond, st.wMilliseconds, lpszLog);
		SetFilePointer(hFile, 0, NULL, FILE_END);

		DWORD dwWritten;
		WriteFile(hFile, lpszLog2, lstrlen(lpszLog2), &dwWritten, NULL);
		CloseHandle(hFile);

		va_end(Mark);
	}

	static void DrawRect(HDC hdc, Vector2 Origin, int iWidth, int iHeight)
    {
		int Ox = (int)Origin.x, Oy = (int)Origin.y;
		int W = (int)iWidth / 2, H = (int)iHeight / 2;

		Rectangle(hdc, Ox - W, Oy - H, Ox + W, Oy + H);
	}

	static void DrawCircle(HDC hdc, Vector2 Origin, int iRadius)
    {
		int Ox = (int)Origin.x, Oy = (int)Origin.y;

		Ellipse(hdc, Ox - iRadius, Oy - iRadius, Ox + iRadius, Oy + iRadius);
	}

	static void DrawLine(HDC hdc, Vector2 From, Vector2 To)
    {
		int Fx = (int)From.x, Fy = (int)From.y;
		int Tx = (int)To.x, Ty = (int)To.y;

		MoveToEx(hdc, Fx, Fy, NULL);
		LineTo(hdc, Tx, Ty);
	}
}

#endif
