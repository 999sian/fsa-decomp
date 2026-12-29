// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x8013d9a4-0x8013dd14 (1 functions). split_file divides it into the game's real files.
#include "types.h"

extern "C" void* __register_global_object(void* object, void* destructor, void* regmem);
extern "C" void fn_80133414(void*, int);
extern "C" void* fn_8013DD14(void* param_1, s16 param_2);
extern char lbl_80292694[];
extern char lbl_802935B0[];

struct NaviTracker_8013D9A4;
typedef void (NaviTracker_8013D9A4::*Setter_8013D9A4)(f32);
typedef f32 (NaviTracker_8013D9A4::*Getter_8013D9A4)();

struct EntryBase_8013D9A4 {
    EntryBase_8013D9A4() { vtable = lbl_80292694; }

    void* vtable;
};

// Connects a value's id (-1 ends the table) to the member functions that set and get it.
struct Entry_8013D9A4 : public EntryBase_8013D9A4 {
    Entry_8013D9A4(s32 i, const Setter_8013D9A4& s, const Getter_8013D9A4& g) {
        vtable = lbl_802935B0;
        id = i;
        setter = s;
        getter = g;
    }
    // An entry without member functions.
    Entry_8013D9A4(s32 i) {
        vtable = lbl_802935B0;
        id = i;
        setter = 0;
        getter = 0;
    }
    // Copies other into an entry of the table, as a copy constructor would.
    Entry_8013D9A4* construct(const Entry_8013D9A4& other) {
        vtable = lbl_80292694;
        vtable = lbl_802935B0;
        id = other.id;
        setter = other.setter;
        getter = other.getter;
        return this;
    }
    ~Entry_8013D9A4() {
        vtable = lbl_802935B0;
        fn_80133414(this, 0);
    }

    s32 id;
    Setter_8013D9A4 setter;
    Getter_8013D9A4 getter;
};

struct Accessors_8013D9A4 {
    Setter_8013D9A4 setter;
    Getter_8013D9A4 getter;
};

extern Accessors_8013D9A4 lbl_802933D8[4];

// lbl_802C6788: one destructor record for each entry, then the table itself (lbl_802C67C4).
static u8 sRegmem0_8013D9A4[0xc];
static u8 sRegmem1_8013D9A4[0xc];
static u8 sRegmem2_8013D9A4[0xc];
static u8 sRegmem3_8013D9A4[0xc];
static u8 sRegmem4_8013D9A4[0xc];
static u8 sEntries_8013D9A4[5][sizeof(Entry_8013D9A4)];

extern "C" void fn_8013D9A4(void) {
    Accessors_8013D9A4* accessors = lbl_802933D8;
    __register_global_object(
        ((Entry_8013D9A4*)sEntries_8013D9A4)[0].construct(Entry_8013D9A4(7, accessors[0].setter, accessors[0].getter)),
        (void*)fn_8013DD14, sRegmem0_8013D9A4);
    __register_global_object(
        ((Entry_8013D9A4*)sEntries_8013D9A4)[1].construct(Entry_8013D9A4(6, accessors[1].setter, accessors[1].getter)),
        (void*)fn_8013DD14, sRegmem1_8013D9A4);
    __register_global_object(
        ((Entry_8013D9A4*)sEntries_8013D9A4)[2].construct(Entry_8013D9A4(8, accessors[2].setter, accessors[2].getter)),
        (void*)fn_8013DD14, sRegmem2_8013D9A4);
    __register_global_object(
        ((Entry_8013D9A4*)sEntries_8013D9A4)[3].construct(Entry_8013D9A4(9, accessors[3].setter, accessors[3].getter)),
        (void*)fn_8013DD14, sRegmem3_8013D9A4);
    __register_global_object(((Entry_8013D9A4*)sEntries_8013D9A4)[4].construct(Entry_8013D9A4(-1)),
        (void*)fn_8013DD14, sRegmem4_8013D9A4);
}

__declspec(section ".ctors") void (*lbl_801F0CFC)(void) = fn_8013D9A4;
