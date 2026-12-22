/* Synthetic Linux-host compatibility smoke test; no game or device I/O. */
#include "xbox_winnt.h"
#include <assert.h>
#include <pthread.h>
#include <stdio.h>

static SRWLOCK rw = SRWLOCK_INIT;
static unsigned counter;
static void *increment(void *unused) {
    (void)unused;
    for (unsigned i=0;i<2500;i++) {
        AcquireSRWLockExclusive(&rw);
        ++counter;
        ReleaseSRWLockExclusive(&rw);
    }
    return NULL;
}
static BOOL WINAPI init_callback(PINIT_ONCE once, PVOID arg, PVOID *ctx) {
    (void)once; (void)ctx;
    ++*(int *)arg;
    return TRUE;
}
int main(void) {
    CRITICAL_SECTION cs;
    InitializeCriticalSection(&cs);
    EnterCriticalSection(&cs);
    assert(TryEnterCriticalSection(&cs));
    LeaveCriticalSection(&cs);
    LeaveCriticalSection(&cs);
    DeleteCriticalSection(&cs);
    puts("PASS recursive critical section");
    pthread_t workers[4];
    for (unsigned i=0;i<4;i++) assert(pthread_create(&workers[i],NULL,increment,NULL)==0);
    for (unsigned i=0;i<4;i++) assert(pthread_join(workers[i],NULL)==0);
    AcquireSRWLockShared(&rw);
    assert(counter==10000);
    ReleaseSRWLockShared(&rw);
    puts("PASS exclusive/shared SRW lock, 10000 increments");
    HANDLE a=CreateEventW(NULL,FALSE,FALSE,NULL);
    assert(a && WaitForSingleObject(a,0)==WAIT_TIMEOUT);
    assert(SetEvent(a) && WaitForSingleObject(a,0)==WAIT_OBJECT_0);
    assert(WaitForSingleObject(a,0)==WAIT_TIMEOUT && CloseHandle(a));
    puts("PASS auto-reset event");
    HANDLE m=CreateEventW(NULL,TRUE,FALSE,NULL);
    assert(m && SetEvent(m));
    assert(WaitForSingleObject(m,0)==WAIT_OBJECT_0);
    assert(WaitForSingleObject(m,0)==WAIT_OBJECT_0);
    assert(ResetEvent(m) && WaitForSingleObject(m,0)==WAIT_TIMEOUT && CloseHandle(m));
    puts("PASS manual-reset event");
    HANDLE sem=CreateSemaphoreW(NULL,0,2,NULL);
    LONG previous=-1;
    assert(sem && WaitForSingleObject(sem,0)==WAIT_TIMEOUT);
    assert(ReleaseSemaphore(sem,1,&previous) && previous==0);
    assert(WaitForSingleObject(sem,0)==WAIT_OBJECT_0);
    assert(WaitForSingleObject(sem,0)==WAIT_TIMEOUT && CloseHandle(sem));
    puts("PASS semaphore normal release/wait");
    HANDLE heap=GetProcessHeap();
    unsigned char *mem=HeapAlloc(heap,HEAP_ZERO_MEMORY,128);
    assert(mem);
    for (unsigned i=0;i<128;i++) assert(mem[i]==0);
    mem[0]=17; mem[127]=23;
    assert(mem[0]==17 && mem[127]==23 && HeapFree(heap,0,mem));
    puts("PASS heap zero-init and free");
    INIT_ONCE once=INIT_ONCE_STATIC_INIT;
    int init_count=0;
    assert(InitOnceExecuteOnce(&once,init_callback,&init_count,NULL));
    assert(InitOnceExecuteOnce(&once,init_callback,&init_count,NULL));
    assert(init_count==1);
    puts("PASS one-time initialization");
    puts("HOST SMOKE 7/7 PASS");
    return 0;
}
