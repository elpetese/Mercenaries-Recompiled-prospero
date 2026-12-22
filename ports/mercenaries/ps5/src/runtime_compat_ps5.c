/* PS5 additions for the Mercenaries root runtime. */
#include "platform/win32_compat.h"
#include <unistd.h>
#include <string.h>
LONG InterlockedOr(volatile LONG *p, LONG v) { return __atomic_fetch_or(p,v,__ATOMIC_SEQ_CST); }
LONG InterlockedAnd(volatile LONG *p, LONG v) { return __atomic_fetch_and(p,v,__ATOMIC_SEQ_CST); }
LONGLONG InterlockedExchange64(volatile LONGLONG *p, LONGLONG v) { return __atomic_exchange_n(p,v,__ATOMIC_SEQ_CST); }
VOID GetSystemInfo(SYSTEM_INFO *info) {
    if (!info) return;
    memset(info, 0, sizeof(*info));
    long n=sysconf(_SC_NPROCESSORS_ONLN);
    long page=sysconf(_SC_PAGESIZE);
    info->dwNumberOfProcessors=(DWORD)(n>0?n:1);
    if (page > 0) info->dwPageSize=(DWORD)page;
#if defined(__x86_64__)
    info->wProcessorArchitecture=9; /* PROCESSOR_ARCHITECTURE_AMD64 */
#else
    info->wProcessorArchitecture=0xffff; /* unknown */
#endif
    /* Windows-specific address bounds and allocation granularity are not
     * inferred from POSIX page size. Leave unsupported fields zero. */
}
