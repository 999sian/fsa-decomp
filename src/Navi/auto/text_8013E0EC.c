// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x8013e0ec-0x8013e314 (1 functions). split_file divides it into the game's real files.

#include "types.h"

extern "C" void* __register_global_object(void* object, void* destructor, void* regmem);
extern "C" void fn_80133414(void*, int);
extern "C" void* fn_8013E314(void* param_1, s16 param_2);
extern char lbl_80292694[];
extern char lbl_80293738[];

struct NaviTracker_8013E0EC;
typedef void (NaviTracker_8013E0EC::*Setter_8013E0EC)(f32);
typedef f32 (NaviTracker_8013E0EC::*Getter_8013E0EC)();

struct EntryBase_8013E0EC {
    EntryBase_8013E0EC() { vtable = lbl_80292694; }
    EntryBase_8013E0EC(const EntryBase_8013E0EC&) { vtable = lbl_80292694; }

    void* vtable;
};

// Connects a value's id (-1 ends the table) to the member functions that set and get it.
struct Entry_8013E0EC : public EntryBase_8013E0EC {
    Entry_8013E0EC(s32 i, const Setter_8013E0EC& s, const Getter_8013E0EC& g) {
        vtable = lbl_80293738;
        id = i;
        setter = s;
        getter = g;
    }
    // An entry without member functions.
    Entry_8013E0EC(s32 i) {
        vtable = lbl_80293738;
        id = i;
        setter = 0;
        getter = 0;
    }
    // Copies other into an entry of the table, as a copy constructor would.
    Entry_8013E0EC* construct(const Entry_8013E0EC& other) {
        vtable = lbl_80292694;
        vtable = lbl_80293738;
        id = other.id;
        setter = other.setter;
        getter = other.getter;
        return this;
    }
    ~Entry_8013E0EC() {
        vtable = lbl_80293738;
        fn_80133414(this, 0);
    }

    s32 id;
    Setter_8013E0EC setter;
    Getter_8013E0EC getter;
};

struct Accessors_8013E0EC {
    Setter_8013E0EC setter;
    Getter_8013E0EC getter;
};

extern Accessors_8013E0EC lbl_802935D0[2];

// lbl_802C6868: one destructor record for each entry, then the table itself (lbl_802C688C).
static u8 sRegmem0_8013E0EC[0xc];
static u8 sRegmem1_8013E0EC[0xc];
static u8 sRegmem2_8013E0EC[0xc];
static u8 sEntries_8013E0EC[3][sizeof(Entry_8013E0EC)];

extern "C" void fn_8013E0EC(void) {
    Accessors_8013E0EC* accessors = lbl_802935D0;
    __register_global_object(
        ((Entry_8013E0EC*)sEntries_8013E0EC)[0].construct(Entry_8013E0EC(4, accessors[0].setter, accessors[0].getter)),
        (void*)fn_8013E314, sRegmem0_8013E0EC);
    __register_global_object(
        ((Entry_8013E0EC*)sEntries_8013E0EC)[1].construct(Entry_8013E0EC(5, accessors[1].setter, accessors[1].getter)),
        (void*)fn_8013E314, sRegmem1_8013E0EC);
    __register_global_object(((Entry_8013E0EC*)sEntries_8013E0EC)[2].construct(Entry_8013E0EC(-1)),
        (void*)fn_8013E314, sRegmem2_8013E0EC);
}

__declspec(section ".ctors") void (*lbl_801F0D00)(void) = fn_8013E0EC;
