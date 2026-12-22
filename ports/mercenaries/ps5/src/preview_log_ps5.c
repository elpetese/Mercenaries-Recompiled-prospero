#include "preview_log.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int logging_enabled(void)
{
    const char *enabled = getenv("MERCENARIES_PREVIEW_LOG");
    return enabled && enabled[0] && strcmp(enabled, "0");
}

int xbox_preview_log_init(const wchar_t *directory)
{
    (void)directory;
    return logging_enabled();
}

int xbox_preview_log_enabled(void) { return logging_enabled(); }

void xbox_preview_log_eventv(const char *category, const char *format, va_list args)
{
    if (!logging_enabled()) return;
    fprintf(stderr, "[GAME] [%s] ", category ? category : "event");
    vfprintf(stderr, format, args);
    fputc('\n', stderr);
}

void xbox_preview_log_event(const char *category, const char *format, ...)
{
    va_list args;
    va_start(args, format);
    xbox_preview_log_eventv(category, format, args);
    va_end(args);
}

void xbox_preview_log_sample(const char *category, const char *format, ...)
{
    va_list args;
    va_start(args, format);
    xbox_preview_log_eventv(category, format, args);
    va_end(args);
}

void xbox_preview_log_set_crash_context(const char *text) { (void)text; }
void xbox_preview_log_crash(uint32_t code, uintptr_t pc, uint32_t guest_pc,
                            uint32_t eax, uint32_t ecx, uint32_t edx, uint32_t esp)
{
    (void)code; (void)pc; (void)guest_pc; (void)eax; (void)ecx; (void)edx; (void)esp;
}
void xbox_preview_log_shutdown(void) {}
