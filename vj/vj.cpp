// Recompful Joe — the port's own layer over the wiikit runtime.
//
// Linked into wiiboot by vj.cmake. Only what this game alone needs belongs
// here; anything every GameCube game needs goes into wiikit.
#include "mem.h"
#include "rt.h"
#include <cstdio>
#include <cstdlib>

namespace {

// The game was built with a GCC toolchain (SN ProDG), not CodeWarrior: its C
// library's console output is (buf, len) -> len, not MSL's __write_console
// (handle, buf, &count, ref) that wiikit's own hook expects. printf and
// OSReport (the SDK's version banners) end here.
void write_console(PPCContext& c) {
    uint32_t buf = c.r[3], len = c.r[4];
    if (len) std::fwrite(host(buf), 1, len, stdout);
    std::fflush(stdout);
    c.r[3] = len;
}


// TEMP card trace (WIIKIT_CARDDBG)
PPCFunc o_mount, o_check, o_create, o_write, o_free, o_mcb, o_probe;
#define TRACE(fn, tag) void t_##fn(PPCContext& c) { uint32_t a3=c.r[3],a4=c.r[4],a5=c.r[5]; std::fprintf(stderr, "card-api: " tag " r3=%08X r4=%08X r5=%08X\n", a3,a4,a5); o_##fn(c); std::fprintf(stderr, "card-api: " tag " -> %d\n", (int)c.r[3]); }
TRACE(mount, "CARDMountAsync") TRACE(check, "CARDCheckExAsync") TRACE(create, "CARDCreateAsync") TRACE(write, "CARDWriteAsync") TRACE(free, "CARDFreeBlocks") TRACE(mcb, "__CARDMountCallback") TRACE(probe, "CARDProbeEx")

void install() {
    if (std::getenv("WIIKIT_CARDDBG")) { o_mount=ppc_hook("CARDMountAsync",t_mount); o_check=ppc_hook("CARDCheckExAsync",t_check); o_create=ppc_hook("CARDCreateAsync",t_create); o_write=ppc_hook("CARDWriteAsync",t_write); o_free=ppc_hook("CARDFreeBlocks",t_free); o_mcb=ppc_hook("__CARDMountCallback",t_mcb); o_probe=ppc_hook("CARDProbeEx",t_probe); }
    if (!ppc_hook("vj_write_console", write_console)) rt_die("vj_write_console is missing from the build");
}

RtGameLayer layer("Recompful Joe", install);

}  // namespace
