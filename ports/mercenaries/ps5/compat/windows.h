/* The shared scene hooks use the real POSIX Win32 implementation on PS5. */
#ifndef RESOT_PS5_WINDOWS_H
#define RESOT_PS5_WINDOWS_H
#include "platform/win32_compat.h"

#ifndef SRWLOCK_INIT
typedef struct { PVOID Ptr; } SRWLOCK, *PSRWLOCK;
#define SRWLOCK_INIT { NULL }
#endif
typedef struct { USHORT usUsagePage, usUsage; DWORD dwFlags; HWND hwndTarget; } RAWINPUTDEVICE;
VOID InitializeSRWLock(PSRWLOCK lock);
VOID AcquireSRWLockShared(PSRWLOCK lock);
VOID ReleaseSRWLockShared(PSRWLOCK lock);
VOID AcquireSRWLockExclusive(PSRWLOCK lock);
VOID ReleaseSRWLockExclusive(PSRWLOCK lock);
DWORD GetModuleFileNameA(HMODULE module, LPSTR path, DWORD size);
DWORD GetEnvironmentVariableA(LPCSTR name, LPSTR value, DWORD size);
BOOL SetEnvironmentVariableA(LPCSTR name, LPCSTR value);
DWORD GetFileAttributesA(LPCSTR path);
HMODULE GetModuleHandleW(LPCWSTR name);
HANDLE OpenThread(DWORD access, BOOL inherit, DWORD id);
BOOL GetThreadContext(HANDLE thread, PCONTEXT context);
USHORT CaptureStackBackTrace(DWORD skip, DWORD count, PVOID *frames, DWORD *hash);
SHORT GetAsyncKeyState(INT key);
UINT MapVirtualKeyW(UINT code, UINT map_type);
HWND GetForegroundWindow(void);
BOOL IsIconic(HWND window);
BOOL ClipCursor(const RECT *rect);
HCURSOR SetCursor(HCURSOR cursor);
HCURSOR LoadCursorW(HINSTANCE instance, LPCWSTR name);
BOOL SetCursorPos(INT x, INT y);
BOOL GetClientRect(HWND window, RECT *rect);
BOOL ClientToScreen(HWND window, POINT *point);
BOOL GetCursorPos(POINT *point);
BOOL RegisterRawInputDevices(const RAWINPUTDEVICE *devices, UINT count, UINT size);
UINT_PTR SetTimer(HWND window, UINT_PTR id, UINT milliseconds, PVOID callback);
VOID PostQuitMessage(INT code);
DWORD GetPrivateProfileStringA(LPCSTR section, LPCSTR key, LPCSTR fallback,
                               LPSTR out, DWORD size, LPCSTR path);
DWORD GetPrivateProfileSectionA(LPCSTR section, LPSTR out, DWORD size, LPCSTR path);
DWORD GetPrivateProfileIntA(LPCSTR section, LPCSTR key, INT fallback, LPCSTR path);
BOOL WritePrivateProfileStringA(LPCSTR section, LPCSTR key, LPCSTR value, LPCSTR path);
int strcat_s(char *dest, size_t size, const char *src);
int strcpy_s(char *dest, size_t size, const char *src);

#ifndef VK_LBUTTON
#define VK_LBUTTON   0x01
#endif
#ifndef VK_RBUTTON
#define VK_RBUTTON   0x02
#endif
#ifndef VK_CANCEL
#define VK_CANCEL    0x03
#endif
#ifndef VK_MBUTTON
#define VK_MBUTTON   0x04
#endif
#ifndef VK_BACK
#define VK_BACK      0x08
#endif
#ifndef VK_TAB
#define VK_TAB       0x09
#endif
#ifndef VK_RETURN
#define VK_RETURN    0x0D
#endif
#ifndef VK_SHIFT
#define VK_SHIFT     0x10
#endif
#ifndef VK_CONTROL
#define VK_CONTROL   0x11
#endif
#ifndef VK_MENU
#define VK_MENU      0x12
#endif
#ifndef VK_PAUSE
#define VK_PAUSE     0x13
#endif
#ifndef VK_CAPITAL
#define VK_CAPITAL   0x14
#endif
#ifndef VK_ESCAPE
#define VK_ESCAPE    0x1B
#endif
#ifndef VK_SPACE
#define VK_SPACE     0x20
#endif
#ifndef VK_PRIOR
#define VK_PRIOR     0x21
#endif
#ifndef VK_NEXT
#define VK_NEXT      0x22
#endif
#ifndef VK_END
#define VK_END       0x23
#endif
#ifndef VK_HOME
#define VK_HOME      0x24
#endif
#ifndef VK_LEFT
#define VK_LEFT      0x25
#endif
#ifndef VK_UP
#define VK_UP        0x26
#endif
#ifndef VK_RIGHT
#define VK_RIGHT     0x27
#endif
#ifndef VK_DOWN
#define VK_DOWN      0x28
#endif
#ifndef VK_INSERT
#define VK_INSERT    0x2D
#endif
#ifndef VK_DELETE
#define VK_DELETE    0x2E
#endif
#ifndef VK_MULTIPLY
#define VK_MULTIPLY  0x6A
#endif
#ifndef VK_ADD
#define VK_ADD       0x6B
#endif
#ifndef VK_SUBTRACT
#define VK_SUBTRACT  0x6D
#endif
#ifndef VK_DIVIDE
#define VK_DIVIDE    0x6F
#endif
#ifndef VK_F1
#define VK_F1        0x70
#endif
#ifndef VK_F2
#define VK_F2        0x71
#endif
#ifndef VK_F3
#define VK_F3        0x72
#endif
#ifndef VK_F4
#define VK_F4        0x73
#endif
#ifndef VK_F5
#define VK_F5        0x74
#endif
#ifndef VK_F12
#define VK_F12       0x7B
#endif
#ifndef VK_XBUTTON1
#define VK_XBUTTON1  0x05
#endif
#ifndef VK_XBUTTON2
#define VK_XBUTTON2  0x06
#endif
#ifndef VK_CLEAR
#define VK_CLEAR     0x0C
#endif
#ifndef VK_NUMPAD0
#define VK_NUMPAD0   0x60
#endif
#ifndef VK_NUMPAD1
#define VK_NUMPAD1   0x61
#endif
#ifndef VK_NUMPAD2
#define VK_NUMPAD2   0x62
#endif
#ifndef VK_NUMPAD3
#define VK_NUMPAD3   0x63
#endif
#ifndef VK_NUMPAD4
#define VK_NUMPAD4   0x64
#endif
#ifndef VK_NUMPAD5
#define VK_NUMPAD5   0x65
#endif
#ifndef VK_NUMPAD6
#define VK_NUMPAD6   0x66
#endif
#ifndef VK_NUMPAD7
#define VK_NUMPAD7   0x67
#endif
#ifndef VK_NUMPAD8
#define VK_NUMPAD8   0x68
#endif
#ifndef VK_NUMPAD9
#define VK_NUMPAD9   0x69
#endif
#ifndef VK_DECIMAL
#define VK_DECIMAL   0x6E
#endif
#ifndef VK_F6
#define VK_F6        0x75
#endif
#ifndef VK_F7
#define VK_F7        0x76
#endif
#ifndef VK_F8
#define VK_F8        0x77
#endif
#ifndef VK_F11
#define VK_F11       0x7A
#endif
#ifndef VK_LSHIFT
#define VK_LSHIFT    0xA0
#endif
#ifndef VK_RSHIFT
#define VK_RSHIFT    0xA1
#endif
#ifndef VK_LCONTROL
#define VK_LCONTROL  0xA2
#endif
#ifndef VK_RCONTROL
#define VK_RCONTROL  0xA3
#endif
#ifndef VK_LMENU
#define VK_LMENU     0xA4
#endif
#ifndef VK_RMENU
#define VK_RMENU     0xA5
#endif
#ifndef VK_OEM_PLUS
#define VK_OEM_PLUS  0xBB
#endif
#ifndef VK_OEM_COMMA
#define VK_OEM_COMMA 0xBC
#endif
#ifndef VK_OEM_MINUS
#define VK_OEM_MINUS 0xBD
#endif
#ifndef VK_OEM_PERIOD
#define VK_OEM_PERIOD 0xBE
#endif

#define _TRUNCATE ((size_t)-1)
#define INVALID_FILE_ATTRIBUTES 0xFFFFFFFFu
#define MAPVK_VSC_TO_VK_EX 3u
#define CONTEXT_CONTROL 1u
#define CONTEXT_INTEGER 2u
#define THREAD_SUSPEND_RESUME 0x0002u
#define THREAD_GET_CONTEXT 0x0008u
#define THREAD_QUERY_INFORMATION 0x0040u
#define VK_F10 0x79u
#ifndef VK_F11
#define VK_F11 0x7Au
#endif
#define VK_LWIN 0x5Bu
#define VK_RWIN 0x5Cu
#ifndef VK_MENU
#define VK_MENU 0x12u
#endif
#ifndef VK_LMENU
#define VK_LMENU 0xA4u
#endif
#ifndef VK_RMENU
#define VK_RMENU 0xA5u
#endif
#ifndef VK_LSHIFT
#define VK_LSHIFT 0xA0u
#endif
#ifndef VK_RSHIFT
#define VK_RSHIFT 0xA1u
#endif
#ifndef VK_LCONTROL
#define VK_LCONTROL 0xA2u
#endif
#ifndef VK_RCONTROL
#define VK_RCONTROL 0xA3u
#endif
#define IDC_ARROW ((LPCWSTR)32512)
#define VK_F9 0x78u
#define VK_SNAPSHOT 0x2Cu
#define VK_SCROLL 0x91u
#define VK_NUMLOCK 0x90u
#define VK_APPS 0x5Du
#define MAPVK_VK_TO_CHAR 2u
#define WM_SYSKEYDOWN 0x0104u
#define WM_SYSKEYUP 0x0105u
#define WM_TIMER 0x0113u
#define WM_KILLFOCUS 0x0008u
#define WM_DESTROY 0x0002u
#define WM_ACTIVATEAPP 0x001Cu
#define WM_SETCURSOR 0x0020u
#define WM_INPUT 0x00FFu
#define HTCLIENT 1u
#define WHEEL_DELTA 120
#define GET_WHEEL_DELTA_WPARAM(wp) ((short)(((wp) >> 16) & 0xffff))
#define RID_INPUT 0x10000003u
#define RIM_TYPEMOUSE 0u
#define MOUSE_MOVE_ABSOLUTE 1u
typedef HANDLE HRAWINPUT;
typedef struct { DWORD dwType, dwSize; HANDLE hDevice; WPARAM wParam; } RAWINPUTHEADER;
typedef struct { USHORT usFlags; union { ULONG ulButtons; struct { USHORT usButtonFlags, usButtonData; }; }; ULONG ulRawButtons; LONG lLastX, lLastY; ULONG ulExtraInformation; } RAWMOUSE;
typedef struct { RAWINPUTHEADER header; union { RAWMOUSE mouse; } data; } RAWINPUT;
static inline UINT GetRawInputData(HRAWINPUT input, UINT command, PVOID data, UINT *size, UINT header_size) {
    (void)input; (void)command; (void)data; (void)size; (void)header_size;
    return 0;
}
#define WM_LBUTTONDOWN 0x0201u
#define WM_RBUTTONDOWN 0x0204u
#define WM_MBUTTONDOWN 0x0207u
#define WM_XBUTTONDOWN 0x020Bu
#define WM_MOUSEWHEEL 0x020Au
#define LoadCursor(instance, name) LoadCursorW((instance), (name))
#define _snprintf_s(dest, size, count, ...) snprintf((dest), (size), __VA_ARGS__)
#endif
