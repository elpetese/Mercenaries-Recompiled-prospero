#include "dev_menu.h"
#include <stdlib.h>
#include <stdio.h>
int merc_plugins_update(void) { return 1; }
void merc_plugins_show_error(void) {}
/* The Windows developer UI is disabled in this native build. */
void recomp_dev_menu_init(HWND owner, void (*bookmark)(void)) { (void)owner;(void)bookmark; }
int recomp_dev_menu_allowed(void) { return 0; }
int recomp_developer_logging_enabled(void) { return getenv("MERCENARIES_DEVELOPER_LOG")!=NULL; }
void recomp_dev_menu_set_display_callback(void (*callback)(int)) { (void)callback; }
void recomp_dev_menu_toggle(void) { fputs("[PS5] Desktop developer UI is unavailable\n",stderr); }
void recomp_dev_freecam_toggle(void) { recomp_dev_menu_toggle(); }
int recomp_dev_menu_visible(void) { return 0; }
int recomp_dev_menu_camera_input(int keyboard) { (void)keyboard;return 0; }
const DevVehicle *recomp_dev_vehicle_at(unsigned index) { (void)index;return NULL; }
unsigned recomp_dev_vehicle_count(void) { return 0; }
int recomp_dev_take_spawn(unsigned *index) { (void)index;return 0; }
int recomp_dev_take_boids(void) { return 0; }
void recomp_dev_request_boids(void) { recomp_dev_menu_toggle(); }
void recomp_dev_spawn_result(int success,const char *message) { (void)success;(void)message; }
void recomp_dev_spawn_progress(const char *message) { (void)message; }
void recomp_dev_overlay_init(void) {}
void recomp_dev_overlay_set(int enabled) { if(enabled)recomp_dev_menu_toggle(); }

/* Desktop-only developer commands have no pending native UI requests. */
const DevVehicle *recomp_dev_troop_at(unsigned index) { (void)index;return NULL; }
unsigned recomp_dev_troop_count(void) { return 0; }
unsigned recomp_dev_battle_flags(void) { return 0; }
void recomp_dev_battle_set(unsigned flags) { if(flags)recomp_dev_menu_toggle(); }
unsigned recomp_dev_take_relation(void) { return 0; }
void recomp_dev_relation_result(int success,const char *message)
{ fprintf(stderr,"[PS5 relations] success=%d %s\n",success,message?message:""); }
void recomp_dev_transition_result(int success,const char *message)
{ fprintf(stderr,"[PS5 transition] success=%d %s\n",success,message?message:""); }
int recomp_mod_delete_latest_save(void)
{ fputs("[PS5] Permadeath save removal is unavailable\n",stderr);return 0; }
void trace_dump_stream_manager(void)
{ fputs("[PS5] Desktop stream-manager diagnostics are unavailable\n",stderr); }
static void unsupported_watchpoint(void)
{ static int told;if(!told++){fputs("[PS5] Native hardware watchpoints are unavailable\n",stderr);} }
void recomp_arm_redscene_watchpoint(uint32_t address) { (void)address;unsupported_watchpoint(); }
void recomp_arm_havok_stack_watchpoint(uint32_t address) { (void)address;unsupported_watchpoint(); }
void recomp_arm_transition_pool_watchpoint(uint32_t address)
{ (void)address;if(getenv("MERCENARIES_TRACE_TRANSITION_POOL_COUNT"))unsupported_watchpoint(); }
void recomp_transition_pool_reset_checkpoint(uint32_t address)
{
    extern ptrdiff_t g_xbox_mem_offset;
    if(!getenv("MERCENARIES_TRACE_TRANSITION_POOL_COUNT") || address<0x10000 || address>0x03fffffc)return;
    uint32_t count=*(const uint32_t *)((uintptr_t)g_xbox_mem_offset+address);
    fprintf(stderr,"[TRANSITION-POOL-RESET] guest=%08X count=%u\n",address,count);
    if(count>32)TerminateProcess(GetCurrentProcess(),0xe5u);
}
