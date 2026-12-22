/* Xbox dispatcher events for the root Mercenaries CPU and native GPU thread.
 * SignalState in guest RAM remains authoritative, including direct guest resets. */
#include "guest_event_ps5.h"
#include "platform/win32_compat.h"
#include <stdint.h>
#include <string.h>
#include <stdio.h>
extern ptrdiff_t g_xbox_mem_offset;
extern void xbox_kernel_service_hardware_interrupts(void);
extern void xbox_kernel_service_guest_timers(void);
extern void xbox_kernel_service_guest_dpcs(void);
#define RAM_END UINT32_C(0x04000000)
#define INVALID_PARAMETER UINT32_C(0xc000000d)
static unsigned char *guest(uint32_t address)
{ return (unsigned char *)((uintptr_t)g_xbox_mem_offset+address); }
static int valid(uint32_t address,uint32_t bytes)
{ return g_xbox_mem_offset && address>=0x10000 && !(address&3) && bytes<=RAM_END && address<=RAM_END-bytes; }
int resot_ps5_is_guest_event(uint32_t address)
{ return valid(address,16) && guest(address)[0]<=1 && guest(address)[2]==4; }
int resot_ps5_initialize_guest_event(uint32_t address,uint32_t type,uint32_t initial)
{
    if(!valid(address,16)||type>1)return 0;
    unsigned char *p=guest(address);memset(p,0,16);p[0]=(unsigned char)type;p[2]=4;
    uint32_t head=address+8;memcpy(p+8,&head,4);memcpy(p+12,&head,4);
    __atomic_store_n((int32_t *)(p+4),initial?1:0,__ATOMIC_RELEASE);return 1;
}
int32_t resot_ps5_set_guest_event(uint32_t address,int state)
{
    if(!resot_ps5_is_guest_event(address))return (int32_t)INVALID_PARAMETER;
    return __atomic_exchange_n((int32_t *)(guest(address)+4),state?1:0,__ATOMIC_ACQ_REL);
}
void xbox_GuestSetEvent(uint32_t address)
{
    if(!resot_ps5_is_guest_event(address)) {
        fprintf(stderr,"[PS5 event] invalid GPU event %08X\n",address);return;
    }
    resot_ps5_set_guest_event(address,1);
}
uint32_t resot_ps5_wait_guest_event(uint32_t address,uint32_t timeout_address,int alertable,int (*deliver_apc)(void))
{
    if(!resot_ps5_is_guest_event(address))return INVALID_PARAMETER;
    uint64_t deadline=UINT64_MAX;
    if(timeout_address) {
        if(!valid(timeout_address,8))return INVALID_PARAMETER;
        int64_t due;memcpy(&due,guest(timeout_address),8);uint64_t ticks;
        if(due<0)ticks=(uint64_t)(-(due+1))+1;
        else {
            FILETIME now;GetSystemTimeAsFileTime(&now);
            uint64_t current=((uint64_t)now.dwHighDateTime<<32)|now.dwLowDateTime;
            ticks=(uint64_t)due>current?(uint64_t)due-current:0;
        }
        uint64_t ms=ticks/10000+(ticks%10000!=0),now=GetTickCount64();
        deadline=ms>UINT64_MAX-now?UINT64_MAX:now+ms;
    }
    for(;;) {
        int32_t *signal=(int32_t *)(guest(address)+4);
        int32_t state=__atomic_load_n(signal,__ATOMIC_ACQUIRE);
        if(state>0) {
            if(guest(address)[0]==0)return 0; /* notification: stays signaled */
            if(__atomic_compare_exchange_n(signal,&state,0,0,__ATOMIC_ACQ_REL,__ATOMIC_ACQUIRE))return 0;
            continue;
        }
        if(alertable && deliver_apc && deliver_apc())return 0xc0; /* STATUS_USER_APC */
        if(deadline!=UINT64_MAX && GetTickCount64()>=deadline)return 0x102; /* STATUS_TIMEOUT */
        xbox_kernel_service_hardware_interrupts();
        xbox_kernel_service_guest_timers();xbox_kernel_service_guest_dpcs();
        Sleep(1);
    }
}
