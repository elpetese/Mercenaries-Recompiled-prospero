/* Original synthetic tests for isolated, portable host utility code. */
#include "pad_ps5.h"
#include "platform/win32_compat.h"
#include <stddef.h>
#include "nv2a_combiner.h"
#include "nv2a_vsh_interp.h"
#include <math.h>
#include <stdio.h>
#include <string.h>
static int near(float a, float b) { return fabsf(a-b)<0.0001f; }
int main(void) {
    XBOX_GAMEPAD gp, zero;
    ResotPadData sample;
    memset(&zero, 0, sizeof zero);
    memset(&sample, 0, sizeof sample);
    memset(&gp, 0xff, sizeof gp);
    resot_ps5_translate_pad(&sample, &gp);
    if (memcmp(&gp, &zero, sizeof gp)) return 1;
    sample.connected=1;
    sample.lx=sample.ly=sample.rx=sample.ry=128;
    sample.l2=69; sample.r2=101;
    resot_ps5_translate_pad(&sample, &gp);
    if (gp.sThumbLX || gp.sThumbLY || gp.sThumbRX || gp.sThumbRY ||
        gp.bAnalogButtons[XBOX_BUTTON_LTRIGGER]!=69 ||
        gp.bAnalogButtons[XBOX_BUTTON_RTRIGGER]!=101) return 2;
    puts("Synthetic controller neutral and disconnected checks passed");
    float color[4];
    nv2a_rc_unpack(0x80402010u, color);
    if (!near(color[0],64.f/255.f) || !near(color[1],32.f/255.f) ||
        !near(color[2],16.f/255.f) || !near(color[3],128.f/255.f)) return 3;
    puts("Synthetic NV2A color conversion passed");
    const float value[4]={0.25f,0.5f,0.75f,1.f};
    nv2a_vsh_set_constant(0,value);
    const float *actual=nv2a_vsh_constant(0);
    if (!actual) return 4;
    for (int i=0;i<4;i++) if (!near(actual[i],value[i])) return 5;
    puts("Synthetic vertex constant round trip passed");
    _Static_assert(sizeof(SYSTEM_INFO)==48, "Win64 SYSTEM_INFO layout");
    _Static_assert(offsetof(SYSTEM_INFO,dwNumberOfProcessors)==32, "Win64 processor count offset");
    SYSTEM_INFO info;
    memset(&info, 0xff, sizeof info);
    GetSystemInfo(&info);
    if (!info.dwNumberOfProcessors || !info.dwPageSize || info.lpMinimumApplicationAddress || info.lpMaximumApplicationAddress) return 6;
    puts("Portable system information initialization passed");
    return 0;
}
