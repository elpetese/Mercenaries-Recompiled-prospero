/* PS5 additions for the Mercenaries root runtime. */
#include "platform/win32_compat.h"
#include <unistd.h>
LONG InterlockedOr(volatile LONG *p, LONG v) { return __atomic_fetch_or(p,v,__ATOMIC_SEQ_CST); }
LONG InterlockedAnd(volatile LONG *p, LONG v) { return __atomic_fetch_and(p,v,__ATOMIC_SEQ_CST); }
LONGLONG InterlockedExchange64(volatile LONGLONG *p, LONGLONG v) { return __atomic_exchange_n(p,v,__ATOMIC_SEQ_CST); }
VOID GetSystemInfo(SYSTEM_INFO *info) {
    if (!info) return;
    long n=sysconf(_SC_NPROCESSORS_ONLN);
    info->dwNumberOfProcessors=(DWORD)(n>0?n:1);
}
