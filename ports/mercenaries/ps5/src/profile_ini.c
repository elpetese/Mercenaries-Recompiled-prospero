#define _POSIX_C_SOURCE 200809L
#include <windows.h>
#include <ctype.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

/* PayloadSDK does not export POSIX getline. Read a complete line locally. */
static ssize_t ps5_getline(char **line,size_t *capacity,FILE *stream)
{
    if(!line||!capacity||!stream){errno=EINVAL;return -1;}
    size_t used=0;
    for(;;) {
        int ch=fgetc(stream);
        if(ch==EOF && !used)return -1;
        if(used+1>=*capacity || !*line) {
            size_t next=*capacity>=128 ? *capacity*2 : 128;
            if(next<=*capacity){errno=ENOMEM;return -1;}
            char *grown=realloc(*line,next);if(!grown)return -1;
            *line=grown;*capacity=next;
        }
        if(ch==EOF)break;
        (*line)[used++]=(char)ch;
        if(ch=='\n')break;
    }
    (*line)[used]=0;return (ssize_t)used;
}
static void native_path(char *path)
{
    for (; *path; ++path) if (*path == '\\') *path = '/';
}

static char *trim(char *text)
{
    while (isspace((unsigned char)*text)) ++text;
    char *end = text + strlen(text);
    while (end > text && isspace((unsigned char)end[-1])) --end;
    *end = 0;
    return text;
}

static int equal_fold(const char *a, const char *b)
{
    while (*a && *b && tolower((unsigned char)*a) == tolower((unsigned char)*b)) { ++a; ++b; }
    return !*a && !*b;
}

static DWORD profile(const char *section, const char *key, const char *fallback,
                     char *out, DWORD size, const char *path, int all_keys)
{
    char host_path[MAX_PATH];
    snprintf(host_path, sizeof(host_path), "%s", path);
    native_path(host_path);
    FILE *file = fopen(host_path, "rb");
    char line[4096], active[256] = "";
    DWORD used = 0;
    if (size) out[0] = 0;
    if (file) {
        while (fgets(line, sizeof(line), file)) {
            char *entry = trim(line);
            size_t len = strlen(entry);
            if (!len || entry[0] == ';' || entry[0] == '#') continue;
            if (entry[0] == '[' && len > 2 && entry[len - 1] == ']') {
                entry[len - 1] = 0;
                snprintf(active, sizeof(active), "%s", trim(entry + 1));
                continue;
            }
            if (!equal_fold(active, section)) continue;
            char *sep = strchr(entry, '=');
            if (!sep) continue;
            *sep++ = 0;
            char *name = trim(entry), *value = trim(sep);
            if (all_keys) {
                size_t n = strlen(name) + 1;
                if (n + 1 > size - used) break;
                memcpy(out + used, name, n); used += (DWORD)n;
            } else if (equal_fold(name, key)) {
                size_t n = strlen(value);
                if (size) { if (n >= size) n = size - 1; memcpy(out, value, n); out[n] = 0; used = (DWORD)n; }
                fclose(file);
                return used;
            }
        }
        fclose(file);
        if (all_keys && size > used) { out[used] = 0; return used ? used + 1 : 0; }
    }
    if (!all_keys && size) {
        const char *value = fallback ? fallback : "";
        size_t n = strlen(value); if (n >= size) n = size - 1;
        memcpy(out, value, n); out[n] = 0; return (DWORD)n;
    }
    return 0;
}

DWORD GetPrivateProfileStringA(LPCSTR section, LPCSTR key, LPCSTR fallback,
                               LPSTR out, DWORD size, LPCSTR path)
{
    if (!section || !out || !path) return 0;
    return profile(section, key, fallback, out, size, path, key == NULL);
}

DWORD GetPrivateProfileSectionA(LPCSTR section, LPSTR out, DWORD size, LPCSTR path)
{
    if (!section || !out || !path || size < 2) return 0;
    out[0] = out[1] = 0;
    return profile(section, NULL, NULL, out, size, path, 1);
}

DWORD GetPrivateProfileIntA(LPCSTR section, LPCSTR key, INT fallback, LPCSTR path)
{
    char value[64];
    if (!GetPrivateProfileStringA(section, key, "", value, sizeof(value), path) || !value[0])
        return (DWORD)fallback;
    char *end;
    long parsed = strtol(value, &end, 0);
    return end != value && !*trim(end) ? (DWORD)parsed : (DWORD)fallback;
}

DWORD GetModuleFileNameA(HMODULE module, LPSTR out, DWORD size)
{
    if (module || !out || !size) return 0;
    const char *dir = getenv("MERCENARIES_PS5_DATA_DIR");
    if (!dir || !*dir) dir = "/data/mercenaries/PPSA99024";
    char path[MAX_PATH];
    int n = snprintf(path, sizeof(path), "%s\\eboot.bin", dir);
    if (n < 0 || (size_t)n >= sizeof(path)) return 0;
    if ((DWORD)n >= size) { memcpy(out, path, size); return size; }
    memcpy(out, path, (size_t)n + 1);
    return (DWORD)n;
}

int strcat_s(char *dest, size_t size, const char *src)
{
    if (!dest || !src || !size) return EINVAL;
    size_t used = strnlen(dest, size), add = strlen(src);
    if (used == size || add >= size - used) { dest[0] = 0; return ERANGE; }
    memcpy(dest + used, src, add + 1);
    return 0;
}

int strcpy_s(char *dest, size_t size, const char *src)
{
    if (!dest || !src || !size) return EINVAL;
    size_t n = strlen(src);
    if (n >= size) { dest[0] = 0; return ERANGE; }
    memcpy(dest, src, n + 1);
    return 0;
}

DWORD GetEnvironmentVariableA(LPCSTR name, LPSTR value, DWORD size)
{
    const char *source = name ? getenv(name) : NULL;
    if (!source) { if (size && value) value[0] = 0; return 0; }
    size_t n = strlen(source);
    if (!size || !value) return n >= UINT32_MAX ? UINT32_MAX : (DWORD)n + 1;
    if (n >= size) { value[0] = 0; return n >= UINT32_MAX ? UINT32_MAX : (DWORD)n + 1; }
    memcpy(value, source, n + 1);
    return (DWORD)n;
}
BOOL SetEnvironmentVariableA(LPCSTR name, LPCSTR value)
{ return name && (value ? setenv(name, value, 1) : unsetenv(name)) == 0; }

DWORD GetFileAttributesA(LPCSTR path)
{
    if (!path) return INVALID_FILE_ATTRIBUTES;
    char host_path[MAX_PATH]; snprintf(host_path, sizeof(host_path), "%s", path);
    native_path(host_path);
    struct stat info;
    if (stat(host_path, &info)) return INVALID_FILE_ATTRIBUTES;
    return S_ISDIR(info.st_mode) ? 0x10u : 0x80u;
}

HMODULE GetModuleHandleW(LPCWSTR name) { (void)name; return NULL; }
HANDLE OpenThread(DWORD access, BOOL inherit, DWORD id)
{ (void)access; (void)inherit; (void)id; return NULL; }
BOOL GetThreadContext(HANDLE thread, PCONTEXT context)
{ (void)thread; (void)context; return FALSE; }
USHORT CaptureStackBackTrace(DWORD skip, DWORD count, PVOID *frames, DWORD *hash)
{ (void)skip; (void)count; (void)frames; if (hash) *hash = 0; return 0; }
UINT MapVirtualKeyW(UINT code, UINT map_type) { (void)code; (void)map_type; return 0; }
HWND GetForegroundWindow(void) { return NULL; }
BOOL IsIconic(HWND window) { (void)window; return FALSE; }
BOOL ClipCursor(const RECT *rect) { (void)rect; return TRUE; }
HCURSOR SetCursor(HCURSOR cursor) { (void)cursor; return NULL; }
HCURSOR LoadCursorW(HINSTANCE instance, LPCWSTR name) { (void)instance; (void)name; return NULL; }
BOOL SetCursorPos(INT x, INT y) { (void)x; (void)y; return FALSE; }
BOOL GetClientRect(HWND window, RECT *rect) { (void)window; if (rect) memset(rect, 0, sizeof(*rect)); return FALSE; }
BOOL ClientToScreen(HWND window, POINT *point) { (void)window; (void)point; return FALSE; }
BOOL GetCursorPos(POINT *point) { if (point) memset(point, 0, sizeof(*point)); return FALSE; }

BOOL WritePrivateProfileStringA(LPCSTR section, LPCSTR key, LPCSTR value, LPCSTR path)
{
    if (!section || !key || !path) return FALSE;
    char host_path[MAX_PATH], temporary[MAX_PATH];
    snprintf(host_path, sizeof(host_path), "%s", path);
    native_path(host_path);
    int tn = snprintf(temporary, sizeof(temporary), "%s.tmp", host_path);
    if (tn < 0 || (size_t)tn >= sizeof(temporary)) return FALSE;
    FILE *input = fopen(host_path, "rb");
    char **lines = NULL;
    size_t count = 0, capacity = 0;
    char *line = NULL;
    size_t line_capacity = 0;
    if (input) {
        while (ps5_getline(&line, &line_capacity, input) >= 0) {
            if (count == capacity) {
                size_t next = capacity ? capacity * 2 : 32;
                char **grown = realloc(lines, next * sizeof(*grown));
                if (!grown) { fclose(input); free(line); goto fail; }
                lines = grown; capacity = next;
            }
            lines[count] = strdup(line);
            if (!lines[count++]) { fclose(input); free(line); goto fail; }
        }
        fclose(input);
    }
    free(line);
    size_t section_begin = count, section_end = count, key_line = count;
    int found_section = 0, inside = 0;
    for (size_t i = 0; i < count; ++i) {
        char *entry = trim(lines[i]);
        size_t len = strlen(entry);
        if (entry[0] == '[' && len > 2 && entry[len - 1] == ']') {
            if (inside) { section_end = i; inside = 0; }
            entry[len - 1] = 0;
            if (equal_fold(trim(entry + 1), section)) {
                found_section = 1; inside = 1; section_begin = i + 1;
                section_end = count;
            }
        } else if (inside) {
            char *equal = strchr(entry, '=');
            if (equal) { *equal = 0; if (equal_fold(trim(entry), key)) key_line = i; }
        }
    }
    if (key_line < count) {
        if (value) {
            size_t n = strlen(key) + strlen(value) + 3;
            char *replacement = malloc(n);
            if (!replacement) goto fail;
            snprintf(replacement, n, "%s=%s\n", key, value);
            free(lines[key_line]); lines[key_line] = replacement;
        } else {
            free(lines[key_line]);
            memmove(lines + key_line, lines + key_line + 1,
                    (count - key_line - 1) * sizeof(*lines));
            --count;
            if (key_line < section_end) --section_end;
        }
    } else if (value) {
        if (!found_section) {
            if (count == capacity) {
                size_t next = capacity ? capacity + 2 : 32;
                char **grown = realloc(lines, next * sizeof(*grown));
                if (!grown) goto fail;
                lines = grown; capacity = next;
            }
            char heading[300]; snprintf(heading, sizeof(heading), "[%s]\n", section);
            lines[count] = strdup(heading);
            if (!lines[count++]) goto fail;
            section_end = count;
        }
        size_t n = strlen(key) + strlen(value) + 3;
        char *replacement = malloc(n);
        if (!replacement) goto fail;
        snprintf(replacement, n, "%s=%s\n", key, value);
        if (count == capacity) {
            size_t next = capacity ? capacity + 2 : 32;
            char **grown = realloc(lines, next * sizeof(*grown));
            if (!grown) { free(replacement); goto fail; }
            lines = grown; capacity = next;
        }
        memmove(lines + section_end + 1, lines + section_end,
                (count - section_end) * sizeof(*lines));
        lines[section_end] = replacement; ++count;
    }
    FILE *output = fopen(temporary, "wb");
    if (!output) goto fail;
    for (size_t i = 0; i < count; ++i)
        if (fputs(lines[i], output) == EOF) { fclose(output); remove(temporary); goto fail; }
    if (fclose(output) || rename(temporary, host_path)) { remove(temporary); goto fail; }
    for (size_t i = 0; i < count; ++i) free(lines[i]);
    free(lines);
    return TRUE;
fail:
    for (size_t i = 0; i < count; ++i) free(lines[i]);
    free(lines);
    return FALSE;
}

/* Desktop raw mouse registration/timers are not available on the PS5 host.
 * Gamepads are polled by input_ps5.c and the SDL event loop drives shutdown. */
BOOL RegisterRawInputDevices(const RAWINPUTDEVICE *devices,UINT count,UINT size)
{ (void)devices;(void)count;(void)size;SetLastError(50u);return FALSE; }
UINT_PTR SetTimer(HWND window,UINT_PTR id,UINT ms,PVOID callback)
{ (void)window;(void)id;(void)ms;(void)callback;SetLastError(50u);return 0; }
VOID PostQuitMessage(INT code)
{ extern void resot_ps5_request_quit(void);(void)code;resot_ps5_request_quit(); }
