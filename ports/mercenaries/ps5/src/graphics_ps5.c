/* Native presentation and optional frame diagnostics for Mercenaries PS5. */
#include "platform/win32_compat.h"
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
extern void nv2a_hw_flush_present(void);
extern void nv2a_hw_idle_present(void);
extern int nv2a_hw_readback(uint32_t *,uint32_t,uint32_t);
extern const char *resot_ps5_data_dir(void);
static pthread_mutex_t state_lock=PTHREAD_MUTEX_INITIALIZER;
static void (*present_callback)(void);
static void (*submission_callback)(uint64_t,int64_t,int64_t);
static uint32_t submission_source;
static uint64_t submission_count;
static char queued_path[1024],series_prefix[960];
static unsigned series_interval,series_remaining,series_index;
static uint64_t series_due;
static void put32(unsigned char *p,uint32_t v) { for(unsigned i=0;i<4;i++)p[i]=(unsigned char)(v>>(8*i)); }
void d3d8_DebugCaptureFrameToPath(const char *path)
{
    const uint32_t width=1280,height=720;
    if(!path||!*path)return;
    uint32_t *pixels=malloc((size_t)width*height*4);
    if(!pixels || !nv2a_hw_readback(pixels,width,height)) {
        fprintf(stderr,"[PS5 capture] no native frame available: %s\n",path);
        free(pixels);return;
    }
    unsigned char header[54]={0};header[0]='B';header[1]='M';header[26]=1;header[28]=32;
    put32(header+2,54+width*height*4);put32(header+10,54);put32(header+14,40);
    put32(header+18,width);put32(header+22,(uint32_t)-(int32_t)height);
    put32(header+34,width*height*4);
    FILE *f=fopen(path,"wb");
    int ok=0;
    if(f) {
        ok=fwrite(header,1,sizeof header,f)==sizeof header && fwrite(pixels,4,(size_t)width*height,f)==(size_t)width*height;
        if(fclose(f))ok=0;
    }
    if(!ok)fprintf(stderr,"[PS5 capture] could not write %s\n",path);
    free(pixels);
}
void d3d8_DebugArmFlipCapture(const char *path)
{
    if(!path||!*path)return;
    pthread_mutex_lock(&state_lock);
    if(!queued_path[0])snprintf(queued_path,sizeof queued_path,"%s",path);
    pthread_mutex_unlock(&state_lock);
}
void d3d8_DebugQueueFrameCapture(const char *path) { d3d8_DebugArmFlipCapture(path); }
void d3d8_DebugStartDisplayCapture(const char *prefix,unsigned interval,unsigned limit)
{
    if(!prefix||!*prefix||!limit)return;
    pthread_mutex_lock(&state_lock);
    snprintf(series_prefix,sizeof series_prefix,"%s",prefix);
    series_interval=interval>60000?60000:interval;
    series_remaining=limit>256?256:limit;series_index=0;series_due=0;
    pthread_mutex_unlock(&state_lock);
}
void d3d8_DebugSetPresentCallback(void (*fn)(void))
{ pthread_mutex_lock(&state_lock);present_callback=fn;pthread_mutex_unlock(&state_lock); }
void d3d8_DebugSetSubmissionCallback(void (*fn)(uint64_t,int64_t,int64_t))
{ pthread_mutex_lock(&state_lock);submission_callback=fn;pthread_mutex_unlock(&state_lock); }
void d3d8_DebugSetSubmissionSource(uint32_t source)
{ pthread_mutex_lock(&state_lock);submission_source=source;pthread_mutex_unlock(&state_lock); }
uint32_t d3d8_DebugGetSubmissionSource(void)
{ uint32_t v;pthread_mutex_lock(&state_lock);v=submission_source;pthread_mutex_unlock(&state_lock);return v; }
/* Called by the native executor after processing the guest's FLIP_STALL. */
void merc_ps5_frame_presented(void)
{
    char path[1024]={0},series[1024]={0};
    void (*present)(void);void (*submission)(uint64_t,int64_t,int64_t);uint64_t count;
    uint64_t now=GetTickCount64();LARGE_INTEGER ticks={0},frequency={0};
    pthread_mutex_lock(&state_lock);
    count=++submission_count;present=present_callback;submission=submission_callback;
    if(queued_path[0]){memcpy(path,queued_path,sizeof path);queued_path[0]=0;}
    if(series_remaining && now>=series_due) {
        snprintf(series,sizeof series,"%s_%04u.bmp",series_prefix,series_index++);
        --series_remaining;series_due=now+series_interval;
    }
    pthread_mutex_unlock(&state_lock);
    if(submission && QueryPerformanceCounter(&ticks) && QueryPerformanceFrequency(&frequency))
        submission(count,ticks.QuadPart,frequency.QuadPart);
    if(present)present();
    if(path[0])d3d8_DebugCaptureFrameToPath(path);
    if(series[0])d3d8_DebugCaptureFrameToPath(series);
}
void d3d8_PresentFrame(void)
{ nv2a_hw_flush_present();nv2a_hw_idle_present(); }
void d3d8_DebugCaptureFrameNow(void)
{
    char path[1100];snprintf(path,sizeof path,"%s/logs/frame.bmp",resot_ps5_data_dir());
    d3d8_DebugCaptureFrameToPath(path);
}
