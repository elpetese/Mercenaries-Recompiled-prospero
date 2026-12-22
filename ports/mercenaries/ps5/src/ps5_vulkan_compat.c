#include <stddef.h>
#include <stdio.h>

/* GCC CPU dispatch metadata: all zero selects the generic implementation. */
unsigned int __cpu_model[3] = { 0, 0, 0 };

/* Mesa uses this only for optional GPU fault reports, unsupported on PS5. */
FILE *open_memstream(char **buffer, size_t *size)
{
    if (buffer) *buffer = NULL;
    if (size) *size = 0;
    return NULL;
}

/* The available PS5 AGC driver does not export this optional tessellation
 * setup call; this title's RADV path does not use hardware tessellation. */
int sceAgcDriverSetHsOffchipParam(unsigned int granularity, unsigned int buffering)
{
    (void)granularity;
    (void)buffering;
    return 0;
}

/* Optional Vulkan annotation hooks are no-ops for this renderer. */
__attribute__((visibility("hidden"))) void annotate_CmdBindPipeline(void) {}
__attribute__((visibility("hidden"))) void annotate_CmdBindPipelineShaderGroupNV(void) {}
