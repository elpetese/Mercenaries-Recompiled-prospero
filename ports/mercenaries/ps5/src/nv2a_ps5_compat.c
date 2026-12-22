#include "nv2a_pgraph_d3d11.h"
#include <string.h>

/* The native NV2A runtime owns stream state; these calls only mirror it into
 * the Windows D3D11 preview counters and capture hooks. */
void pgraph_d3d11_set_guest_stream(uint32_t stream, uint32_t offset, uint32_t stride)
{ (void)stream; (void)offset; (void)stride; }
void pgraph_d3d11_set_guest_fvf(uint32_t fvf) { (void)fvf; }
void pgraph_d3d11_get_stats(PgraphD3D11Stats *out) { if (out) memset(out, 0, sizeof(*out)); }
void pgraph_d3d11_reset_gameplay_capture_series(void) {}

/* Optional PC replacement-texture registration is not a native renderer API.
 * Failure tells the callers to retain their original Xbox textures. */
int pgraph_d3d11_register_ui_texture(uint32_t o,uint32_t w,uint32_t h,const uint32_t *p)
{ (void)o;(void)w;(void)h;(void)p;return 0; }
int pgraph_d3d11_register_world_texture(uint32_t o,uint32_t w,uint32_t h,const uint32_t *p)
{ (void)o;(void)w;(void)h;(void)p;return 0; }
