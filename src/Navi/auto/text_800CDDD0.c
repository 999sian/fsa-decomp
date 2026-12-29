// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x800cddd0-0x800cde98 (1 functions). split_file divides it into the game's real files.
struct Unk800CDDD0Obj { void* vtbl; signed char a; int b; signed char c; float d; float e; signed char f; float g; float h; signed char i; };
struct Unk800CDDD0Copy { int w[6]; };

extern "C" void* __register_global_object(void* obj, void* dtor, void* reg);
extern "C" void fn_800CDD88(void);
extern "C" char lbl_80288B0C[];
extern "C" char lbl_802C5708[];
extern "C" char lbl_802889F0[];
extern "C" float lbl_80300EE0;
extern "C" float lbl_80300EE4;
extern "C" float lbl_80300EE8;
extern "C" float lbl_80300EEC;
extern "C" Unk800CDDD0Obj g_naviBingoHIO;

extern "C" void fn_800CDDD0(void) {
    char* p = lbl_802889F0;
    g_naviBingoHIO.vtbl = lbl_80288B0C;
    g_naviBingoHIO.a = -1;
    g_naviBingoHIO.b = 0;
    g_naviBingoHIO.c = 30;
    g_naviBingoHIO.d = lbl_80300EE0;
    g_naviBingoHIO.e = lbl_80300EE4;
    g_naviBingoHIO.f = 10;
    g_naviBingoHIO.g = lbl_80300EE8;
    g_naviBingoHIO.h = lbl_80300EEC;
    g_naviBingoHIO.i = 30;
    __register_global_object(&g_naviBingoHIO, (void*)fn_800CDD88, lbl_802C5708);
    *(Unk800CDDD0Copy*)(p + 0x60) = *(Unk800CDDD0Copy*)(p + 0x48);
}
