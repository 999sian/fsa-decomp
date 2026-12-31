// TU 0x8045ba84-0x8045bce4.
#include "types.h"

extern "C" void Camera_ProjectToScreen(void* obj, u32 p2, u32 p3, u32 p4, void* out);
extern "C" char* gGraphicsMgr;

extern "C" void fn_8045BA84(u32 a, void* out) {
    Camera_ProjectToScreen(*(void**)(gGraphicsMgr + 0x24), a, 1, 1, out);
}

// The compiler emits __sinit_tu_8045ba84_cpp here. Each shared JAudio pool has
// a guard so only the first initializer constructs it and registers its destructor.
#include "JSystem/JAudio/JASFakeMatchFSA.h"
