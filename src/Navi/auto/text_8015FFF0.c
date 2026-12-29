#include "types.h"
#include "Navi/JSystem/JKRArchive.h"

struct NaviArchiveSizeOps {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual u32 getSize(void*);
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void setExpandSize(NaviJKRFileEntry*, u32);
    virtual u32 getExpandSize(NaviJKRFileEntry*);
};
extern "C" int fn_801E6578(void* a, void* b);
extern "C" void* JKRArchive_sCurrentDirID;
extern void* JKRFileLoader_sCurrentVolume;
extern "C" void* fn_801611A8(void*, char*, void*);
extern "C" void* fn_801615C4(void);
extern "C" void JKRHeap_free(void*, int);
extern "C" void* fn_80160D88(void*, char*, void*);
extern "C" int fn_801C7D34(void*);
extern "C" void fn_80166FC4(void*, void*);
extern "C" void fn_8011C9EC(const char*, int, const char*, ...);
extern "C" char lbl_802EE2EC[];
extern "C" char JKRFileLoader_sVolumeList[];
extern "C" char lbl_802981A8[];
extern "C" char lbl_802981B8[];
extern "C" char lbl_802FE368[4];
extern "C" void fn_801BE3A0(void*);
extern "C" void fn_801BDEE4(void*, void*, int);
extern "C" void fn_801BE47C(void*);
extern "C" void fn_801BDE1C(void*, void*, int);
// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x8015fff0-0x80164978 (90 functions). split_file divides it into the game's real files.

extern "C" void fn_8015AB1C(void*);
extern "C" void fn_8015FC80(void*, int);
extern char lbl_80297CE8[];
extern char lbl_80298208[];
extern "C" void fn_80166C08(void*, int);
extern "C" s32 fn_80166680(void* a, void* b, u32 c, u32 d);
extern "C" void fn_80161678(u16* p, void* s);
extern "C" void* fn_8015FFF0(void* param_1, s16 param_2) {
    if (param_1) {
        fn_80166C08(param_1, 0);
        if (param_2 > 0) {
            fn_8015AB1C(param_1);
        }
    }
    return param_1;
}

extern "C" void* fn_80160044(void* self, void* obj, void* start, u16 count) {
    extern char lbl_80297C8C[];
    extern char lbl_80297C7C[];
    struct Obj {
        virtual void v0(); virtual void v1();
    };
    u8* p = (u8*)self;
    *(void**)(p + 0xc) = lbl_80297C8C;
    *(u8*)(p + 0x10) = 0;
    *(u8*)(p + 0x11) = 0;
    *(void**)(p + 0xc) = lbl_80297C7C;
    *(void**)(p + 0x14) = obj;
    *(u8*)(p + 0x10) = (s32)count > 0;
    *(s32*)(p + 0x18) = (s32)start;
    *(s32*)(p + 0x1c) = (s32)start + count - 1;
    *(s32*)(p + 0x20) = *(s32*)(p + 0x18);
    ((Obj*)(p + 0xc))->v1();
    return self;
}

extern "C" u8 fn_801604EC(void*, void*, s32);
extern "C" u8 fn_801600D0(u8* p) {
    struct Entry {
        u8 type;
        u8 pad;
        u16 id;
        u32 offset;
    } e;
    if (*(u8*)(p + 0x10) != 0) {
        *(u8*)(p + 0x10) = *(s32*)(p + 0x20) <= *(s32*)(p + 0x1c);
        if (*(u8*)(p + 0x10) != 0) {
            *(u8*)(p + 0x10) = fn_801604EC(*(void**)(p + 0x14), &e, *(s32*)(p + 0x20));
            *(u32*)(p + 0x0) = e.offset;
            *(s32*)(p + 0x4) = *(s32*)(p + 0x20);
            *(u16*)(p + 0x8) = e.id;
            *(u16*)(p + 0xa) = e.type;
            *(u8*)(p + 0x11) = (*(u16*)(p + 0xa) >> 1) & 1;
            (*(s32*)(p + 0x20))++;
        }
    }
    return *(u8*)(p + 0x10);
}

extern char lbl_80297C8C[];
extern "C" void* fn_8016017C(void* param_1, s16 param_2) {
    if (param_1 != nullptr) {
        *(void**)((u8*)param_1 + 0xc) = (void*)lbl_80297C8C;
        if (param_2 > 0) {
            fn_8015AB1C(param_1);
        }
    }
    return param_1;
}

extern "C" void* fn_801601C4(void* ptr, s16 param_2) {
    extern char lbl_80297C8C[];
    extern char lbl_80297C7C[];
    if (ptr != nullptr) {
        *(void**)((u8*)ptr + 0xc) = lbl_80297C7C;
        if (ptr != nullptr) {
            *(void**)((u8*)ptr + 0xc) = lbl_80297C8C;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" void* fn_8015A9A8(int, void*, int);

extern "C" void* JKRArchive_check_mount_already(s32 id, void* owner) {
    extern void* JKRHeap_sCurrentHeap;
    void** node;
    u8* p;
    if (owner == 0) {
        owner = JKRHeap_sCurrentHeap;
    }
    for (node = *(void***)JKRFileLoader_sVolumeList; node != 0; node = (void**)node[3]) {
        p = (u8*)node[0];
        if (*(u32*)(p + 0x2c) == 0x52415243 && *(s32*)(p + 0x40) == id && *(void**)(p + 0x38) == owner) {
            (*(s32*)(p + 0x34))++;
            return p;
        }
    }
    return 0;
}

extern "C" u8* JKRMemArchive_construct(u8*, void*, void*);
extern "C" u8* fn_80161EC0(u8*, void*, void*);
extern "C" u8* fn_80162AD0(u8*, void*, void*);
extern "C" u8* fn_801636F8(u8*, void*, void*);
extern "C" void* fn_8016028C(s32 id, int mode, void* heap, s32 direction) {
    struct Archive {
        virtual ~Archive();
    };
    void* archive;
    void* mounted = JKRArchive_check_mount_already(id, heap);
    if (mounted) {
        return mounted;
    }
    s32 align = -4;
    if (direction == 1) {
        align = 4;
    }
    switch (mode) {
    case 1: {
        void* p = fn_8015A9A8(0x70, heap, align);
        if (p) {
            p = JKRMemArchive_construct((u8*)p, (void*)id, (void*)direction);
        }
        archive = p;
        break;
    }
    case 2: {
        void* p = fn_8015A9A8(0x6c, heap, align);
        if (p) {
            p = fn_80161EC0((u8*)p, (void*)id, (void*)direction);
        }
        archive = p;
        break;
    }
    case 3: {
        void* p = fn_8015A9A8(0x6c, heap, align);
        if (p) {
            p = fn_80162AD0((u8*)p, (void*)id, (void*)direction);
        }
        archive = p;
        break;
    }
    case 4: {
        void* p = fn_8015A9A8(0x80, heap, align);
        if (p) {
            p = fn_801636F8((u8*)p, (void*)id, (void*)direction);
        }
        archive = p;
        break;
    }
    }
    if (archive && !*((u8*)archive + 0x3c)) {
        delete (Archive*)archive;
        archive = NULL;
    }
    return archive;
}

extern "C" BOOL fn_80160464(void* self, char* p) {
    void* r;
    BOOL found;
    if (*p == '/') {
        p++;
        if (*p == 0) {
            p = NULL;
        }
        r = fn_80160D88(self, p, 0);
    } else {
        r = fn_80160D88(self, p, JKRArchive_sCurrentDirID);
    }
    found = r != NULL;
    if (found) {
        JKRFileLoader_sCurrentVolume = self;
        JKRArchive_sCurrentDirID = (void*)(((s32)r - *(s32*)((u8*)self + 0x48)) / 16);
    }
    return found;
}

extern "C" int fn_80160564(void* a, void* b, void* p) {
    struct Obj {
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual int v18(void* a, void* b);
        u8 pad[0x28];
        u32 m2c;
    };
    int ret = 0;
    void** node;
    if (p != 0) {
        return ((Obj*)p)->v18(a, b);
    }
    for (node = *(void***)JKRFileLoader_sVolumeList; node != 0; node = (void**)node[3]) {
        Obj* o = (Obj*)node[0];
        if (o->m2c == 0x52415243) {
            ret = o->v18(a, b);
            if (ret != 0) {
                break;
            }
        }
    }
    return ret;
}

extern "C" int fn_8016061C(void* a, char* p) {
    struct Obj {
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
        virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
        virtual void v12(); virtual void v13();
        virtual int v40(void*, int);
    };
    extern void* JKRArchive_sCurrentDirID;
    extern void* fn_801611A8(void*, char*, void*);
    Obj* o = (Obj*)a;
    void* r;
    if (*p == '/') {
        r = fn_801611A8(o, p + 1, 0);
    } else {
        r = fn_801611A8(o, p, JKRArchive_sCurrentDirID);
    }
    if (r != 0) {
        return o->v40(r, 0);
    }
    return 0;
}

extern "C" void* fn_80161518(void*, void*);
extern "C" void* fn_801610AC(void*, u32, void*);
extern "C" int fn_80160698(void* self, u32 id, void* name) {
    struct Obj {
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
        virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
        virtual void v12(); virtual void v13();
        virtual int v40(void* r, int b);
    };
    void* r;
    if (id == 0 || id == 0x3f3f3f3f) {
        r = fn_80161518(self, name);
    } else {
        r = fn_801610AC(self, id, name);
    }
    if (r != 0) {
        return ((Obj*)self)->v40(r, 0);
    }
    return 0;
}

extern "C" void* fn_801614F0(void*);
extern "C" int fn_80160718(void* self) {
    struct Obj {
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
        virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
        virtual void v12(); virtual void v13();
        virtual int v40(void* r, int b);
    };
    void* r = fn_801614F0(self);
    if (r != 0) {
        return ((Obj*)self)->v40(r, 0);
    }
    return 0;
}

extern "C" void* fn_801615F8(void*);
extern "C" int fn_8016076C(void* self) {
    struct Obj {
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
        virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
        virtual void v12(); virtual void v13();
        virtual int v40(void* r, int b);
    };
    void* r = fn_801615F8(self);
    if (r != 0) {
        return ((Obj*)self)->v40(r, 0);
    }
    return 0;
}

extern "C" int fn_801607C0(void* self, void* a, void* b, u32 id, void* name) {
    struct Obj {
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
        virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
        virtual void v12(); virtual void v13();
        virtual int v40(void* r, int b);
        virtual void v44(void* a, void* b, void* r, int* out);
    };
    void* r;
    int out;
    if (id == 0 || id == 0x3f3f3f3f) {
        r = fn_80161518(self, name);
    } else {
        r = fn_801610AC(self, id, name);
    }
    if (r != 0) {
        ((Obj*)self)->v44(a, b, r, &out);
        return out;
    }
    return 0;
}

extern "C" int fn_8016086C(void* self, void* a, void* b, char* p) {
    struct Obj {
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
        virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
        virtual void v12(); virtual void v13();
        virtual int v40(void* r, int b);
        virtual void v44(void* a, void* b, void* r, int* out);
    };
    void* r;
    int out;
    if (*p == '/') {
        r = fn_801611A8(self, p + 1, 0);
    } else {
        r = fn_801611A8(self, p, JKRArchive_sCurrentDirID);
    }
    if (r != 0) {
        ((Obj*)self)->v44(a, b, r, &out);
        return out;
    }
    return 0;
}

extern "C" void fn_80160910(u8* p) {
    if (*(void**)(p + 0x44) != NULL && p[0x3c] != 1) {
        u8* entry = *(u8**)(p + 0x4c);
        for (u32 i = 0; i < *(u32*)(*(u8**)(p + 0x44) + 8); i++) {
            if (*(void**)(entry + 0x10) != NULL) {
                JKRHeap_free(*(void**)(entry + 0x10), *(s32*)(p + 0x38));
                *(void**)(entry + 0x10) = NULL;
            }
            entry += 0x14;
        }
    }
}

extern "C" BOOL fn_801609A8(u8* a, void* b) {
    u8* p = (u8*)fn_801615C4();
    if (p == NULL) {
        return 0;
    }
    *(u32*)(p + 0x10) = 0;
    JKRHeap_free(b, *(s32*)(a + 0x38));
    return 1;
}

extern "C" void* fn_801615C4(void);
extern "C" void JKRHeap_free(void*, int);
extern "C" void* fn_80160D88(void*, char*, void*);
extern "C" void* JKRArchive_sCurrentDirID;
extern "C" BOOL fn_80160A08(void) {
    u8* p = (u8*)fn_801615C4();
    if (p == NULL) {
        return 0;
    }
    *(u32*)(p + 0x10) = 0;
    return 1;
}

extern "C" s32 fn_80160A44(void) {
    u8* p = (u8*)fn_801615C4();
    if (p == NULL) {
        return -1;
    }
    return *(s32*)(p + 0xc);
}

extern "C" u16 fn_80160A78(void* a, char* p) {
    u8* r;
    if (p[0] == '/') {
        if (*++p == 0) {
            p = NULL;
        }
        r = (u8*)fn_80160D88(a, p, 0);
    } else {
        r = (u8*)fn_80160D88(a, p, JKRArchive_sCurrentDirID);
    }
    if (r != NULL) {
        return *(u16*)(r + 0xa);
    }
    return 0;
}

extern "C" void* JKRHeap_findFromRoot(void* ptr);
extern "C" void* fn_80160044(void*, void*, void*, u16);
extern "C" void* fn_8015A9A8(int, void*, int);
extern void* JKRHeap_sCurrentHeap;
extern void* JKRHeap_sSystemHeap;
extern void* JKRFileLoader_sCurrentVolume;
#pragma dont_inline on
extern "C" u32 fn_80160AD8(void* self, char* p) {
    u8* r;
    void* obj;
    u32 ret;
    if (*p == '/') {
        p++;
        if (*p == 0) {
            p = NULL;
        }
        r = (u8*)fn_80160D88(self, p, 0);
    } else {
        r = (u8*)fn_80160D88(self, p, JKRArchive_sCurrentDirID);
    }
    if (r != NULL) {
        obj = fn_8015A9A8(0x24, JKRHeap_sSystemHeap, 0);
        if (obj != NULL) {
            ret = (u32)fn_80160044(obj, self, *(void**)(r + 0xc), *(u16*)(r + 0xa));
            return ret;
        }
    }
    return 0;
}
#pragma dont_inline reset
extern "C" void fn_8015FC28(void*);
extern "C" u32 fn_80160B84(void* self) {
    u32* r = (u32*)fn_801614F0(self);
    if (r != 0) {
        return r[1] >> 24;
    }
    return 0;
}

extern "C" void fn_80160BBC(void* self) {
    struct Obj {
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
        virtual void v8(); virtual void v9(); virtual void v10();
    };
    ((Obj*)self)->v10();
}

extern "C" void* fn_80160BE8(void* self) {
    fn_8015FC28(self);
    *(void**)self = lbl_80297CE8;
    *((u8*)self + 0x30) = 0;
    *(s32*)((u8*)self + 0x60) = 1;
    return self;
}

#pragma dont_inline on
extern "C" void* fn_80160C34(void* self, void* a, int b) {
    fn_8015FC28(self);
    *(void**)self = lbl_80297CE8;
    *((u8*)self + 0x30) = 0;
    *((u8*)self + 0x3c) = b;
    *(s32*)((u8*)self + 0x34) = 1;
    *(s32*)((u8*)self + 0x58) = 1;
    *(void**)((u8*)self + 0x38) = JKRHeap_findFromRoot(self);
    if (*(void**)((u8*)self + 0x38) == NULL) {
        *(void**)((u8*)self + 0x38) = JKRHeap_sCurrentHeap;
    }
    *(void**)((u8*)self + 0x40) = a;
    if (JKRFileLoader_sCurrentVolume == NULL) {
        JKRFileLoader_sCurrentVolume = self;
        JKRArchive_sCurrentDirID = NULL;
    }
    return self;
}
#pragma dont_inline reset

#pragma dont_inline on
extern "C" void* fn_80160CDC(void* param_1, s16 param_2) {
    if (param_1 != nullptr) {
        *(void**)param_1 = (void*)lbl_80297CE8;
        fn_8015FC80(param_1, 0);
        if (param_2 > 0) {
            fn_8015AB1C(param_1);
        }
    }
    return param_1;
}

extern "C" u32 fn_80160D3C(void* self, u16* p, u32 off, u16 id) {
    if (*p != id) {
        return 0;
    }
    return fn_801E6578((u8*)(*(u32*)((u8*)self + 0x54)) + off, p + 2) == 0;
}

extern "C" char* fn_80161710(u16*, char*, s8);
extern "C" void* fn_80161874(void*, char**, s8);
extern "C" int fn_801618B8(int);
extern "C" u16 fn_801618C0(u16*);
#pragma use_lmw_stmw off
extern "C" void* fn_80160D88(void* self, char* path, void* index) {
    u16 name0[132];
    int i0;
    char* next0;
    u8* entry0;
    u8* dir0;
    if (!path) return *(u8**)((u8*)self+0x48) + (u32)index * 16;
    next0 = fn_80161710(name0, path, '/');
    dir0 = *(u8**)((u8*)self+0x48) + (u32)index * 16;
    entry0 = *(u8**)((u8*)self+0x4c) + *(u32*)(dir0+12)*20;
    u8* strings0 = *(u8**)((u8*)self+0x54);
    for (i0=0; i0<*(u16*)(dir0+10); i0++, entry0+=20) {
        u32 off = *(u32*)(entry0+4) & 0xffffff;
        u16 id = *(u16*)(entry0+2);
        u16 hash = name0[0];
        bool equal = hash != id ? false : fn_801E6578(strings0 + off, name0+2) == 0;
        if (equal) {
            if ((*(u32*)(entry0+4) >> 24) & 2) {
                u32 child0 = *(u32*)(entry0+8);
                u16 name1[132];
                int i1;
                char* next1;
                u8* entry1;
                u8* dir1;
                if (!next0) return *(u8**)((u8*)self+0x48) + child0 * 16;
                next1 = fn_80161710(name1, next0, '/');
                dir1 = *(u8**)((u8*)self+0x48) + child0 * 16;
                entry1 = *(u8**)((u8*)self+0x4c) + *(u32*)(dir1+12)*20;
                u8* strings1 = *(u8**)((u8*)self+0x54);
                for (i1=0; i1<*(u16*)(dir1+10); i1++, entry1+=20) {
                    u32 off = *(u32*)(entry1+4) & 0xffffff;
                    u16 id = *(u16*)(entry1+2);
                    u16 hash = name1[0];
                    bool equal = hash != id ? false : fn_801E6578(strings1 + off, name1+2) == 0;
                    if (equal) {
                        if ((*(u32*)(entry1+4) >> 24) & 2) {
                            u32 child1 = *(u32*)(entry1+8);
                            u16 name2[132];
                            int i2;
                            char* next2;
                            u8* entry2;
                            u8* dir2;
                            if (!next1) return *(u8**)((u8*)self+0x48) + child1 * 16;
                            next2 = fn_80161710(name2, next1, '/');
                            dir2 = *(u8**)((u8*)self+0x48) + child1 * 16;
                            entry2 = *(u8**)((u8*)self+0x4c) + *(u32*)(dir2+12)*20;
                            for (i2=0; i2<*(u16*)(dir2+10); i2++, entry2+=20) {
                                u32 off = *(u32*)(entry2+4) & 0xffffff;
                                u16 id = *(u16*)(entry2+2);
                                bool equal = fn_801618C0(name2) != id ? false : fn_801E6578(*(u8**)((u8*)self+0x54) + off, (void*)fn_801618B8((int)name2)) == 0;
                                if (equal) {
                                    if ((*(u32*)(entry2+4) >> 24) & 2) {
                                        u32 child2 = *(u32*)(entry2+8);
                                        u16 name3[132];
                                        int i3;
                                        char* next3;
                                        u8* entry3;
                                        u8* dir3;
                                        next3 = next2;
                                        if (!next3) return *(u8**)((u8*)self+0x48) + child2 * 16;
                                        fn_80161874(name3, &next3, '/');
                                        dir3 = *(u8**)((u8*)self+0x48) + child2 * 16;
                                        entry3 = *(u8**)((u8*)self+0x4c) + *(u32*)(dir3+12)*20;
                                        for (i3=0; i3<*(u16*)(dir3+10); i3++, entry3+=20) {
                                            u32 off = *(u32*)(entry3+4) & 0xffffff;
                                            u16 id = *(u16*)(entry3+2);
                                            u8 equal = (u8)fn_80160D3C(self, name3, off, id);
                                            if (equal) {
                                                if ((*(u32*)(entry3+4) >> 24) & 2) {
                                                    u32 child3 = *(u32*)(entry3+8);
                                                    return fn_80160D88(self, next3, (void*)child3);
                                                }
                                                break;
                                            }
                                        }
                                        return NULL;
                                    }
                                    break;
                                }
                            }
                            return NULL;
                        }
                        break;
                    }
                }
                return NULL;
            }
            break;
        }
    }
    return NULL;
}
#pragma use_lmw_stmw reset

extern "C" void* fn_801610AC(void* p, u32 key, void* name) {
    u16 buf[2];
    u8 tmp[0x124];
    u8* e;
    u8* a;
    u8* base;
    s32 i;
    u32 n;
    u32 off;
    if (key != 0) {
        fn_80161678(buf, name);
        n = **(u32**)((u8*)p + 0x44);
        e = *(u8**)((u8*)p + 0x48);
        while (n != 0) {
            if (*(u32*)e == key) {
                break;
            }
            e += 0x10;
            n--;
        }
        if (n == 0) {
            e = NULL;
        }
        if (e != NULL) {
            a = *(u8**)((u8*)p + 0x4c) + *(u32*)(e + 0xc) * 0x14;
            base = *(u8**)((u8*)p + 0x54);
            for (i = 0; i < *(u16*)(e + 0xa); i++) {
                off = *(u32*)(a + 4) & 0xffffff;
                if (buf[0] != *(u16*)(a + 2)) {
                    off = 0;
                }
                if (fn_801E6578(base + off, tmp) == 0) {
                    return a;
                }
                a += 0x14;
            }
        }
    }
    return NULL;
}

#pragma use_lmw_stmw off
extern "C" void* fn_801611A8(void* self, char* path, void* index) {
    u16 name0[132];
    u8* entry0;
    int i0;
    char* next0;
    u8* dir0;
    if (path) {
        next0 = fn_80161710(name0, path, '/');
        dir0 = *(u8**)((u8*)self+0x48) + (u32)index * 16;
        entry0 = *(u8**)((u8*)self+0x4c) + *(u32*)(dir0+12)*20;
        u8* strings0 = *(u8**)((u8*)self+0x54);
        for (i0=0; i0<*(u16*)(dir0+10); i0++, entry0+=20) {
            u32 off = *(u32*)(entry0+4) & 0xffffff;
            u16 id = *(u16*)(entry0+2);
            u16 hash = name0[0];
            bool equal = hash != id ? false : fn_801E6578(strings0 + off, name0+2) == 0;
            if (equal) {
                if ((*(u32*)(entry0+4) >> 24) & 2) {
                    u32 child0 = *(u32*)(entry0+8);
                    u16 name1[132];
                    u8* entry1;
                int i1;
                char* next1;
                u8* dir1;
                    if (next0) {
                        next1 = fn_80161710(name1, next0, '/');
                        dir1 = *(u8**)((u8*)self+0x48) + child0 * 16;
                        entry1 = *(u8**)((u8*)self+0x4c) + *(u32*)(dir1+12)*20;
                        u8* strings1 = *(u8**)((u8*)self+0x54);
                        for (i1=0; i1<*(u16*)(dir1+10); i1++, entry1+=20) {
                            u32 off = *(u32*)(entry1+4) & 0xffffff;
                            u16 id = *(u16*)(entry1+2);
                            u16 hash = name1[0];
                            bool equal = hash != id ? false : fn_801E6578(strings1 + off, name1+2) == 0;
                            if (equal) {
                                if ((*(u32*)(entry1+4) >> 24) & 2) {
                                    u32 child1 = *(u32*)(entry1+8);
                                    u16 name2[132];
                                    int i2;
                            u8* entry2;
                            u8* dir2;
                            char* next2;
                                    if (next1) {
                                        next2 = fn_80161710(name2, next1, '/');
                                        dir2 = *(u8**)((u8*)self+0x48) + child1 * 16;
                                        entry2 = *(u8**)((u8*)self+0x4c) + *(u32*)(dir2+12)*20;
                                        for (i2=0; i2<*(u16*)(dir2+10); i2++, entry2+=20) {
                                            u32 off = *(u32*)(entry2+4) & 0xffffff;
                                            u16 id = *(u16*)(entry2+2);
                                            bool equal = fn_801618C0(name2) != id ? false : fn_801E6578(*(u8**)((u8*)self+0x54) + off, (void*)fn_801618B8((int)name2)) == 0;
                                            if (equal) {
                                                if ((*(u32*)(entry2+4) >> 24) & 2) {
                                                    u32 child2 = *(u32*)(entry2+8);
                                                    u16 name3[132];
                                                    int i3;
                                        u8* entry3;
                                        u8* dir3;
                                        char* next3;
                                                    next3 = next2;
                                                    if (next3) {
                                                        fn_80161874(name3, &next3, '/');
                                                        dir3 = *(u8**)((u8*)self+0x48) + child2 * 16;
                                                        entry3 = *(u8**)((u8*)self+0x4c) + *(u32*)(dir3+12)*20;
                                                        for (i3=0; i3<*(u16*)(dir3+10); i3++, entry3+=20) {
                                                            u32 off = *(u32*)(entry3+4) & 0xffffff;
                                                            u16 id = *(u16*)(entry3+2);
                                                            u8 equal = (u8)fn_80160D3C(self, name3, off, id);
                                                            if (equal) {
                                                                if ((*(u32*)(entry3+4) >> 24) & 2) {
                                                                    u32 child3 = *(u32*)(entry3+8);
                                                                    return fn_801611A8(self, next3, (void*)child3);
                                                                }
                                                                return next3 == NULL ? entry3 : NULL;
                                                            }
                                                        }
                                                    }
                                                    return NULL;
                                                }
                                                return next2 == NULL ? entry2 : NULL;
                                            }
                                        }
                                    }
                                    return NULL;
                                }
                                return next1 == NULL ? entry1 : NULL;
                            }
                        }
                    }
                    return NULL;
                }
                return next0 == NULL ? entry0 : NULL;
            }
        }
    }
    return NULL;
}
#pragma use_lmw_stmw reset

#pragma dont_inline reset

extern "C" void fn_80161678(u16* p, void* s);
extern "C" int fn_801E6578(void* a, void* b);
extern "C" int fn_801E30E8(int c);
#pragma use_lmw_stmw off
extern "C" void* fn_80161518(void* self, void* name) {
    u8* table;
    u8* base;
    char* buf;
    u8* entry;
    u32 i;
    u16 hash[2];
    char tmp[256];
    entry = *(u8**)((u8*)self + 0x4c);
    fn_80161678(hash, name);
    buf = tmp;
    base = *(u8**)((u8*)self + 0x54);
    table = *(u8**)((u8*)self + 0x44);
    for (i = 0; i < *(u32*)(table + 8); i++) {
        u32 off = *(u32*)(entry + 4) & 0xffffff;
        u8 ok;
        if (hash[0] != *(u16*)(entry + 2)) {
            ok = 0;
        } else {
            ok = fn_801E6578(base + off, buf) == 0;
        }
        if (ok) {
            return entry;
        }
        entry += 0x14;
    }
    return 0;
}

#pragma dont_inline on
#pragma use_lmw_stmw off
extern "C" char* fn_80161710(u16* p, char* s, s8 term) {
    s32 i = 0;
    s32 v;
    p[0] = 0;
    while (*s != 0 && *s != term) {
        v = fn_801E30E8(*s);
        p[0] = v + p[0] * 3;
        if (i < 0x100) {
            ((u8*)p)[i++ + 4] = v;
        }
        s++;
    }
    p[1] = i;
    ((u8*)p + i)[4] = 0;
    if (*s != 0) {
        return s + 1;
    }
    return 0;
}
#pragma use_lmw_stmw reset
#pragma dont_inline reset

extern "C" char lbl_80297EF0[];
extern "C" char JKRAramArchive_open(void* p, void* a);
extern "C" void fn_801617D8(u8* p, s32 a, void* v) {
    s32 idx = (a - *(s32*)(p + 0x4c)) / 20;
    void** arr = *(void***)(p + 0x50);
    if (arr == 0) {
        return;
    }
    if ((u32)idx < *(u32*)(*(u8**)(p + 0x44) + 8)) {
        arr[idx] = v;
    } else {
        return;
    }
}

extern "C" void* fn_80161824(u8* p, s32 a) {
    s32 idx = (a - *(s32*)(p + 0x4c)) / 20;
    void** arr = *(void***)(p + 0x50);
    if (arr == 0 || (u32)idx >= *(u32*)(*(u8**)(p + 0x44) + 8)) {
        return 0;
    }
    return arr[idx];
}

#pragma use_lmw_stmw reset
extern "C" void* fn_80160C34(void*, void*, int);
extern "C" void* fn_80164A10(s32, void*, int, u32, int, int, u32, int, int);
extern "C" void DCInvalidateRange(void*, u32);
extern "C" u8 fn_80161A2C(void*, void*, void*);
extern "C" void JSUPtrList_prepend(void*, void*);
extern "C" char lbl_80297DD4[];
extern "C" char JKRFileLoader_sVolumeList[];
extern "C" char* fn_80161710(u16* p, char* s, s8 term);
extern "C" void* fn_80161874(void* a, char** b, s8 term) {
    *b = fn_80161710((u16*)a, *b, term);
    return a;
}

extern "C" int fn_801618B8(int p) { return p + 4; }

extern "C" u16 fn_801618C0(u16* p) { return *p; }

extern "C" u8* JKRMemArchive_construct(u8* p, void* a, void* b) {
    fn_80160C34(p, a, 1);
    *(void**)p = lbl_80297DD4;
    p[0x30] = 0;
    *(void**)(p + 0x60) = b;
    if (!fn_80161A2C(p, a, *(void**)(p + 0x60))) {
        return p;
    }
    *(u32*)(p + 0x2c) = 0x52415243;
    *(int*)(p + 0x28) = *(int*)(p + 0x54) + *(int*)(*(u8**)(p + 0x48) + 4);
    JSUPtrList_prepend(JKRFileLoader_sVolumeList, p + 0x18);
    p[0x30] = 1;
    return p;
}

extern "C" void* fn_80161984(void* param_1, s16 param_2) {
    if (param_1 != nullptr) {
        *(void**)param_1 = (void*)lbl_80297DD4;
        if (*((u8*)param_1 + 0x30) == 1) {
            if (*((u8*)param_1 + 0x6c) != 0 && *(void**)((u8*)param_1 + 0x64) != nullptr) {
                JKRHeap_free(*(void**)((u8*)param_1 + 0x64), *(int*)((u8*)param_1 + 0x38));
            }
            fn_80166FC4(JKRFileLoader_sVolumeList, (u8*)param_1 + 0x18);
            *((u8*)param_1 + 0x30) = 0;
        }
        fn_80160CDC(param_1, 0);
        if (param_2 > 0) {
            fn_8015AB1C(param_1);
        }
    }
    return param_1;
}

extern "C" u8 fn_80161A2C(void* ptr, void* entry, void* direction) {
    NaviJKRMemArchive* p = (NaviJKRMemArchive*)ptr;
    p->arcHeader = 0;
    p->arcInfo = 0;
    p->archiveData = 0;
    p->directories = 0;
    p->fileEntries = 0;
    p->stringTable = 0;
    p->isOpen = 0;
    p->mountDirection = (s32)direction;
    if (p->mountDirection == 1) {
        u32 size;
        p->arcHeader = fn_80164A10((s32)entry, 0, 1, 0, (int)p->heap, 1, 0, (int)&p->compression, (int)&size);
        if (p->arcHeader) DCInvalidateRange(p->arcHeader, size);
    } else {
        u32 size;
        p->arcHeader = fn_80164A10((s32)entry, 0, 1, 0, (int)p->heap, 2, 0, (int)&p->compression, (int)&size);
        if (p->arcHeader) DCInvalidateRange(p->arcHeader, size);
    }
    if (!p->arcHeader) {
        p->mountMode = 0;
    } else {
        p->arcInfo = (NaviJKRArcDataInfo*)((u8*)p->arcHeader + ((u32*)p->arcHeader)[2]);
        p->directories = (NaviJKRDirectory*)((u8*)p->arcInfo + p->arcInfo->directoryOffset);
        p->fileEntries = (NaviJKRFileEntry*)((u8*)p->arcInfo + p->arcInfo->fileEntryOffset);
        p->stringTable = (char*)p->arcInfo + p->arcInfo->stringTableOffset;
        u32* header = (u32*)p->arcHeader;
        p->archiveData = (u8*)((u32)header + header[2] + header[3]);
        p->isOpen = 1;
    }
    return p->mountMode != 0 ? true : false;
}

extern "C" u32 fn_80161B94(u8* a, u8* b, u32* out) {
    if (*(u32*)(b + 0x10) == 0) {
        *(u32*)(b + 0x10) = *(u32*)(a + 0x68) + *(u32*)(b + 0x8);
    }
    if (out != NULL) {
        *out = *(u32*)(b + 0xc);
    }
    return *(u32*)(b + 0x10);
}

extern "C" void* memcpy(void* dst, const void* src, u32 n);
extern "C" u32 fn_80161D1C(u8* src, u32 n, void* dst, u32 size, s32 mode);
extern "C" void* fn_80161BC8(u8* p, void* dst, u32 size, u8* e, u32* out) {
    u32 n;
    s32 mode;
    n = *(u32*)(e + 0xc);
    if (n > size) {
        n = size;
    }
    if (*(void**)(e + 0x10) != 0) {
        memcpy(dst, *(void**)(e + 0x10), n);
    } else {
        u32 f = *(u32*)(e + 4) >> 24;
        if (!(f & 4)) {
            mode = 0;
        } else if (f & 0x80) {
            mode = 2;
        } else {
            mode = 1;
        }
        n = fn_80161D1C(*(u8**)(p + 0x68) + *(u32*)(e + 8), n, dst, size, mode);
    }
    if (out != 0) {
        *out = n;
    }
    return dst;
}

extern "C" void fn_80161C90(u8* p) {
    u8* x;
    u32 i;
    if (*(u32*)(p + 0x44) == 0) {
        return;
    }
    if (p[0x3c] == 1) {
        return;
    }
    x = *(u8**)(p + 0x4c);
    for (i = 0; i < *(u32*)(*(u8**)(p + 0x44) + 0x8); i++) {
        if (*(u32*)(x + 0x10) != 0) {
            *(u32*)(x + 0x10) = 0;
        }
    }
}

extern "C" BOOL fn_80161CE0(void) {
    u8* p = (u8*)fn_801615C4();
    if (p == NULL) {
        return 0;
    }
    *(u32*)(p + 0x10) = 0;
    return 1;
}

extern char lbl_80297D38[];
extern char lbl_80297D4C[];
extern "C" u32 fn_80161D1C(u8* src, u32 n, void* dst, u32 size, s32 mode) {
    switch (mode) {
    case 0:
        if (n > size) {
            n = size;
        }
        memcpy(dst, src, n);
        return n;
    case 1:
    case 2: {
        u32 len = (u32)src[4] << 24 | (u32)src[5] << 16 | (u32)src[6] << 8 | src[7];
        n = len;
        if (len > size) {
            n = size;
        }
        fn_80166680(src, dst, n, 0);
        return n;
    }
    default:
        fn_8011C9EC(lbl_80297D38, 0x2d3, "%s", lbl_80297D4C);
        return 0;
    }
}

extern "C" u32 fn_80161DF4(void* param_1, u8* param_2) {
    struct Obj {
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
        virtual void v8(); virtual void v9(); virtual u32 v10(u8* b);
    };
    u8* p = (u8*)fn_801615C4();
    if (p == NULL) {
        return -1;
    }
    if (((*(u32*)(p + 0x4)) >> 24 & 4) == 0) {
        return ((Obj*)param_1)->v10(param_2);
    }
    return (u32)param_2[4] << 24 | (u32)param_2[5] << 16 | (u32)param_2[6] << 8 | (u32)param_2[7];
}

extern "C" char lbl_80297E28[];
extern "C" char lbl_80297E3C[];
#pragma dont_inline on
extern "C" void* fn_80160BE8(void* self);
extern "C" char lbl_802FE2E0[];
extern "C" void* JKRAramArchive_construct(void* self) {
    fn_80160BE8(self);
    *(void**)self = lbl_80297EF0;
    return self;
}
#pragma dont_inline reset
extern "C" u8* fn_80161EC0(u8* p, void* a, void* b) {
    u8 ok;
    fn_80160C34(p, a, 2);
    *(void**)p = lbl_80297EF0;
    *(void**)(p + 0x60) = b;
    ok = JKRAramArchive_open(p, a);
    if (!ok) {
        return p;
    }
    *(u32*)(p + 0x2c) = 0x52415243;
    *(int*)(p + 0x28) = *(int*)(p + 0x54) + *(int*)(*(u8**)(p + 0x48) + 4);
    JSUPtrList_prepend(JKRFileLoader_sVolumeList, p + 0x18);
    p[0x30] = 1;
    return p;
}

extern char lbl_80297EF0[];
#pragma push
#pragma use_lmw_stmw off
extern "C" void* fn_80161F70(NaviJKRAramArchive* self, s16 param_2) {
    struct VObj {
        virtual ~VObj();
    };
    if (self != nullptr) {
        self->vtable = (void*)lbl_80297EF0;
        if (self->isMounted == 1) {
            if (self->arcInfo) {
                NaviJKRFileEntry* fileEntries = self->fileEntries;
                for (int i = 0; i < self->arcInfo->numFileEntries; i++) {
                    if (fileEntries->data != nullptr) {
                        JKRHeap_free(fileEntries->data, (int)self->heap);
                    }
                    fileEntries++;
                }
                JKRHeap_free(self->arcInfo, (int)self->heap);
                self->arcInfo = nullptr;
            }
            if (self->expandSizes) {
                JKRHeap_free(self->expandSizes, 0);
                self->expandSizes = nullptr;
            }
            if (self->dvdFile) {
                delete (VObj*)self->dvdFile;
            }
            if (self->aramBlock) {
                delete (VObj*)self->aramBlock;
            }
            fn_80166FC4(JKRFileLoader_sVolumeList, self->volumeLink);
            self->isMounted = 0;
        }
        fn_80160CDC(self, 0);
        if (param_2 > 0) {
            fn_8015AB1C(self);
        }
    }
    return self;
}
#pragma pop

#pragma dont_inline on
/**
 * JKRAramArchive::mountFixed: mounts the archive file with this DVD entry number into ARAM, using an archive object
 * that already exists. mountDirection is a NaviJKRMountDirection. Returns 0 if the entry number is invalid, the file
 * is already mounted or it can't be opened.
 */
extern "C" int JKRAramArchive_mountFixed(NaviJKRAramArchive* archive, s32 entryNum, void* mountDirection) {
    if (entryNum < 0) {
        return 0;
    }
    if (JKRArchive_check_mount_already(entryNum, JKRHeap_sCurrentHeap) != NULL) {
        return 0;
    }
    archive->isMounted = FALSE;
    archive->mountDirection = (s32)mountDirection;
    archive->mountMode = NAVI_JKR_MOUNT_ARAM;
    archive->mountCount = 1;
    archive->unk_0x58 = 2;
    archive->heap = JKRHeap_sCurrentHeap;
    archive->entryNum = entryNum;
    if (JKRFileLoader_sCurrentVolume == NULL) {
        JKRFileLoader_sCurrentVolume = archive;
        JKRArchive_sCurrentDirID = NULL;
    }
    u8 opened = JKRAramArchive_open(archive, (void*)entryNum);
    if (opened == 0) {
        return 0;
    }
    archive->volumeType = NAVI_JKR_VOLUME_TYPE_RARC;
    archive->volumeName = archive->stringTable + archive->directories->nameOffset;
    JSUPtrList_prepend(JKRFileLoader_sVolumeList, archive->volumeLink);
    archive->isMounted = TRUE;
    return 1;
}

extern "C" void* fn_80159BE0(u32, int, void*);
extern "C" void* fn_801644F8(void* file, s32 entry);
extern "C" void* JKRHeap_alloc(void* heap, u32, int);
extern "C" void fn_80159CB4(void* heap, void*);
extern "C" int fn_801E2F8C(int alignment);
extern "C" void* memset(void* dst, int, u32);
extern "C" void* fn_80164A10(s32 entry, void*, int, u32, int, int, u32, int, int);
extern "C" void DCInvalidateRange(void* addr, u32);
extern u8* lbl_802FF5A0;
extern "C" void* fn_8015EC90(void*, u32, int);
extern "C" void fn_80165654(s32, u32, int, u32, int, int);
#pragma use_lmw_stmw off
#pragma opt_propagation off
extern "C" char JKRAramArchive_open(void* self_p, void* entryNum_p) {
    struct VDvdFile {
        virtual ~VDvdFile();
    };
    int alignment;
    NaviJKRFileEntry* mem;
    s32 entryNum = (s32)entryNum_p;

    NaviJKRAramArchive* self = (NaviJKRAramArchive*)self_p;
    self->arcInfo = 0;
    self->directories = 0;
    self->fileEntries = nullptr;
    self->stringTable = nullptr;

    self->aramBlock = nullptr;
    void* dvdFile = fn_8015A9A8(0xf8, JKRHeap_sSystemHeap, self->mountDirection == 1 ? 4 : -4);
    if (dvdFile != nullptr) {
        dvdFile = fn_801644F8(dvdFile, entryNum);
    }
    self->dvdFile = dvdFile;
    if (self->dvdFile == nullptr) {
        self->mountMode = 0;
        return 0;
    }

    mem = (NaviJKRFileEntry*)JKRHeap_alloc(JKRHeap_sSystemHeap, 32, -32);
    if (mem == nullptr) {
        self->mountMode = 0;
    } else {
        fn_80164A10(entryNum, mem, 1, 32, 0, 1, 0, (int)&self->compression, 0);
        DCInvalidateRange(mem, 32);
        alignment = -32;
        if (self->mountDirection == 1) alignment = 32;

        u32 infoSize = (mem->size + 31) & ~31;
        self->arcInfo = (NaviJKRArcDataInfo*)fn_80159BE0(infoSize, alignment, self->heap);
        if (self->arcInfo == nullptr) {
            self->mountMode = 0;
        } else {
            fn_80164A10(entryNum, self->arcInfo, 1, infoSize, 0, 1, 32, 0, 0);
            DCInvalidateRange(self->arcInfo, infoSize);

            self->directories = (NaviJKRDirectory*)((u8*)self->arcInfo + self->arcInfo->directoryOffset);
            self->fileEntries = (NaviJKRFileEntry*)((u8*)self->arcInfo + self->arcInfo->fileEntryOffset);
            self->stringTable = (const char*)((u8*)self->arcInfo + self->arcInfo->stringTableOffset);
            self->expandSizes = nullptr;

            u8 compressedFiles = 0;
            NaviJKRFileEntry* fileEntry = self->fileEntries;
            for (int i = 0; i < self->arcInfo->numFileEntries; i++) {
                u8 flag = fileEntry->flagsAndNameOffset >> 24;
                if (flag & 1) {
                    compressedFiles |= (flag & 4);
                }
                fileEntry++;
            }

            if (compressedFiles != 0) {
                int align = fn_801E2F8C(alignment);
                self->expandSizes = (u32*)fn_80159BE0(self->arcInfo->numFileEntries << 2, align, self->heap);
                if (self->expandSizes == nullptr) {
                    JKRHeap_free(self->arcInfo, 0);
                    self->mountMode = 0;
                    goto cleanup;
                }
                memset(self->expandSizes, 0, self->arcInfo->numFileEntries << 2);
            }
            s32 direction = self->mountDirection;
            u32 blockSize = ((u32)mem->data + 31) & ~31;
            u8* aram = lbl_802FF5A0;
            self->aramBlock = fn_8015EC90(*(void**)(aram + 0x94),
                                            blockSize, direction != 1);
            if (self->aramBlock == nullptr) {
                if (self->arcInfo) JKRHeap_free(self->arcInfo, 0);
                if (self->expandSizes) JKRHeap_free(self->expandSizes, 0);
                self->mountMode = 0;
            } else {
                fn_80165654(entryNum, *(u32*)((u8*)self->aramBlock + 0x14), 1,
                            mem->dataOffset + mem->size, 0, 0);
            }
        }
    }
cleanup:
    if (mem != nullptr) {
        fn_80159CB4(JKRHeap_sSystemHeap, mem);
    }
    if (self->mountMode == 0) {
        if (self->dvdFile != nullptr) {
            delete (VDvdFile*)self->dvdFile;
        }
        return 0;
    }
    return 1;
}
#pragma use_lmw_stmw reset
#pragma opt_propagation reset
extern "C" u32 fn_801627E4(u32, u32, void*, int, u8**);
#pragma push
#pragma use_lmw_stmw off
extern "C" void* fn_801624FC(NaviJKRAramArchive* self, NaviJKRFileEntry* fileEntry, u32* pSize) {
    struct VAramArchive {
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
        virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
        virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
        virtual void setExpandSize(NaviJKRFileEntry*, u32);
        virtual u32 getExpandSize(NaviJKRFileEntry*);
    };
    u32 sizeRef;
    u8* data;

    if (pSize == nullptr) {
        pSize = &sizeRef;
    }

    u32 flags = fileEntry->flagsAndNameOffset >> 24;
    int compression;
    if (!(flags & 4)) {
        compression = 0;
    } else if (flags & 128) {
        compression = 2;
    } else {
        compression = 1;
    }

    if (fileEntry->data == nullptr) {
        u32 size = fn_801627E4(fileEntry->dataOffset + *(u32*)((u8*)self->aramBlock + 0x14), fileEntry->size, self->heap, compression, &data);
        *pSize = size;
        if (size == 0) {
            return nullptr;
        }
        fileEntry->data = data;
        if (compression == 2) {
            ((VAramArchive*)self)->setExpandSize(fileEntry, *pSize);
        }
    } else if (compression == 2) {
        *pSize = ((VAramArchive*)self)->getExpandSize(fileEntry);
    } else {
        *pSize = fileEntry->size;
    }

    return fileEntry->data;
}
#pragma pop

extern "C" void fn_8015A580(void*, void*, u32);
extern "C" s32 fn_80162724(u32 src, u32 size, void* dst, u32 dstSize, s32 mode);
#pragma use_lmw_stmw off
extern "C" void* fn_80162620(NaviJKRAramArchive* archive, void* dst, u32 dstSize, NaviJKRFileEntry* entry, u32* outSize) {
    struct Obj {
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
        virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
        virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
        virtual void v16();
        virtual u32 getExpandSize(NaviJKRFileEntry* entry);
    };
    u32 size = entry->size;
    if (size > dstSize) {
        size = dstSize;
    }
    u32 flags = entry->flagsAndNameOffset >> 24;
    s32 mode;
    if (!(flags & 4)) {
        mode = 0;
    } else if (flags & 0x80) {
        mode = 2;
    } else {
        mode = 1;
    }
    if (entry->data == NULL) {
        dstSize = (s32)dstSize & ~0x1f;
        size = fn_80162724(entry->dataOffset + *(u32*)((u8*)archive->aramBlock + 0x14), size, dst, (s32)dstSize, mode);
    } else {
        if (mode == 2) {
            u32 expandSize = ((Obj*)archive)->getExpandSize(entry);
            if (expandSize != 0) {
                size = expandSize;
            }
        }
        if (size > dstSize) {
            size = dstSize;
        }
        fn_8015A580(dst, entry->data, size);
    }
    if (outSize != NULL) {
        *outSize = size;
    }
    return dst;
}
#pragma use_lmw_stmw reset

#pragma dont_inline reset
extern "C" void fn_8015E1F4(void* p, u32 a, u32 b, s32 flag, u32 c, s32 zero, s32 neg, u32* out);
extern "C" s32 fn_80162724(u32 src, u32 size, void* dst, u32 dstSize, s32 mode) {
    u32 out;
    u32 w;
    u32 h;
    h = dstSize & ~0x1f;
    w = (size + 0x1f) & ~0x1f;
    switch (mode) {
    case 0:
        if (w > h) {
            w = h;
        }
        fn_8015E1F4((void*)src, (u32)dst, w, 0, h, 0, -1, &out);
        return out;
    case 1:
    case 2:
        fn_8015E1F4((void*)src, (u32)dst, w, 1, h, 0, -1, &out);
        return out;
    default:
        fn_8011C9EC(lbl_80297E28, 0x28f, "%s", lbl_80297E3C);
        return 0;
    }
}

extern "C" void* fn_80159BE0(u32 size, int align, void* heap);
#pragma use_lmw_stmw off
extern "C" u32 fn_801627E4(u32 src, u32 size, void* heap, int mode, u8** outBuffer) {
    u32 resSize;
    void* allocated;
    u8* buffer;
    u32 alignedSize;
    alignedSize = (size + 0x1f) & ~0x1f;
    switch (mode) {
    case 0:
        allocated = fn_80159BE0(alignedSize, 0x20, heap);
        buffer = (u8*)allocated;
        fn_8015E1F4((void*)src, (u32)buffer, alignedSize, 0, alignedSize, 0, -1, NULL);
        *outBuffer = buffer;
        return size;
    case 1:
    case 2: {
        u8 headerBuffer[64];
        u8* header = (u8*)(((u32)headerBuffer + 0x1f) & ~0x1f);
        fn_8015E1F4((void*)src, (u32)header, 0x20, 0, 0, 0, -1, NULL);
        u32 expandSize = ((u32)header[4] << 24 | (u32)header[5] << 16 | (u32)header[6] << 8 | header[7]) + 0x1f & ~0x1f;
        buffer = (u8*)fn_80159BE0(expandSize, 0x20, heap);
        fn_8015E1F4((void*)src, (u32)buffer, alignedSize, 1, expandSize, (s32)heap, -1, &resSize);
        *outBuffer = buffer;
        return resSize;
    }
    default:
        fn_8011C9EC(lbl_80297E28, 0x2c9, "%s", lbl_80297E3C);
        return 0;
    }
}
#pragma use_lmw_stmw reset

#pragma push
#pragma opt_lifetimes off
#pragma use_lmw_stmw off
extern "C" u32 fn_8016293C(const NaviJKRAramArchive* self, const void* resource) {
    if (self->expandSizes == NULL) {
        return ((NaviArchiveSizeOps*)self)->getSize((void*)resource);
    }
    NaviJKRFileEntry* fileEntry = (NaviJKRFileEntry*)fn_801615C4();
    if (fileEntry == NULL) {
        return -1;
    }
    if (((fileEntry->flagsAndNameOffset >> 24) & 4) == 0) {
        return ((NaviArchiveSizeOps*)self)->getSize((void*)resource);
    }
    u32 expandSize = ((NaviArchiveSizeOps*)self)->getExpandSize(fileEntry);
    if (expandSize != 0) {
        return expandSize;
    }
    u8 buf[64];
    u8* bufPtr = (u8*)(((u32)buf + 31) & ~31);
    fn_8015E1F4((void*)(fileEntry->dataOffset + *(u32*)((u8*)self->aramBlock + 0x14)), (u32)bufPtr, sizeof(buf) / 2, 0, 0, 0, -1, NULL);
    expandSize = (bufPtr[4] << 24) | (bufPtr[5] << 16) | (bufPtr[6] << 8) | bufPtr[7];
    ((NaviArchiveSizeOps*)self)->setExpandSize(fileEntry, expandSize);
    return expandSize;
}
#pragma pop
extern "C" void fn_8015D0B8(void*, int);
extern char lbl_80297E68[];
extern "C" void* fn_80162A70(void* param_1, s16 param_2) {
    if (param_1 != nullptr) {
        *(void**)param_1 = (void*)lbl_80297E68;
        fn_8015D0B8(param_1, 0);
        if (param_2 > 0) {
            fn_8015AB1C(param_1);
        }
    }
    return param_1;
}

extern "C" u8 fn_80162CAC(void*, void*);
extern "C" char lbl_80298054[];
extern "C" u8* fn_80162AD0(u8* p, void* a, void* b) {
    u8 ok;
    fn_80160C34(p, a, 3);
    *(void**)p = lbl_80298054;
    *(void**)(p + 0x60) = b;
    ok = fn_80162CAC(p, a);
    if (!ok) {
        return p;
    }
    *(u32*)(p + 0x2c) = 0x52415243;
    *(int*)(p + 0x28) = *(int*)(p + 0x54) + *(int*)(*(u8**)(p + 0x48) + 4);
    JSUPtrList_prepend(JKRFileLoader_sVolumeList, p + 0x18);
    p[0x30] = 1;
    return p;
}

#pragma push
#pragma use_lmw_stmw off
extern "C" void* fn_80162B80(NaviJKRDvdArchive* self, s16 param_2) {
    struct VDvdFile {
        virtual ~VDvdFile();
    };
    if (self != nullptr) {
        self->vtable = (void*)lbl_80298054;
        if (self->isMounted == 1) {
            if (self->arcInfo) {
                NaviJKRFileEntry* fileEntries = self->fileEntries;
                for (int i = 0; i < self->arcInfo->numFileEntries; i++) {
                    if (fileEntries->data != nullptr) {
                        JKRHeap_free(fileEntries->data, (int)self->heap);
                    }
                    fileEntries++;
                }
                JKRHeap_free(self->arcInfo, (int)self->heap);
                self->arcInfo = nullptr;
            }
            if (self->expandSizes) {
                JKRHeap_free(self->expandSizes, 0);
                self->expandSizes = nullptr;
            }
            if (self->dvdFile) {
                delete (VDvdFile*)self->dvdFile;
            }
            fn_80166FC4(JKRFileLoader_sVolumeList, self->volumeLink);
            self->isMounted = 0;
        }
        fn_80160CDC(self, 0);
        if (param_2 > 0) {
            fn_8015AB1C(self);
        }
    }
    return self;
}

extern "C" void* fn_801644F8(void*, s32);
extern "C" void* JKRHeap_alloc(void*, u32, int);
extern "C" void fn_80159CB4(void*, void*);
extern "C" int fn_801E2F8C(int);
extern "C" void* memset(void*, int, u32);
#pragma push
#pragma use_lmw_stmw off
extern "C" u8 fn_80162CAC(void* self_p, void* entryNum_p) {
    struct VDvdFile {
        virtual ~VDvdFile();
    };
    NaviJKRDvdArchive* self = (NaviJKRDvdArchive*)self_p;
    s32 entryNum = (s32)entryNum_p;

    self->arcInfo = nullptr;
    self->dataOffset = 0;
    self->directories = nullptr;
    self->fileEntries = nullptr;
    self->stringTable = nullptr;

    void* dvdFile = fn_8015A9A8(0xf8, JKRHeap_sSystemHeap, 0);
    if (dvdFile != nullptr) {
        dvdFile = fn_801644F8(dvdFile, entryNum);
    }
    self->dvdFile = dvdFile;
    if (self->dvdFile == nullptr) {
        self->mountMode = 0;
        return 0;
    }

    NaviJKRFileEntry* mem = (NaviJKRFileEntry*)JKRHeap_alloc(JKRHeap_sSystemHeap, 32, 32);
    if (mem == nullptr) {
        self->mountMode = 0;
    } else {
        fn_80164A10(entryNum, mem, 1, 32, 0, 1, 0, (int)&self->compression, 0);
        DCInvalidateRange(mem, 32);
        int alignment = self->mountDirection == 1 ? 32 : -32;

        self->arcInfo = (NaviJKRArcDataInfo*)fn_80159BE0(mem->size, alignment, self->heap);
        if (self->arcInfo == nullptr) {
            self->mountMode = 0;
        } else {
            fn_80164A10(entryNum, self->arcInfo, 1, mem->size, 0, 1, 32, 0, 0);
            DCInvalidateRange(self->arcInfo, mem->size);

            self->directories = (NaviJKRDirectory*)((u8*)self->arcInfo + self->arcInfo->directoryOffset);
            self->fileEntries = (NaviJKRFileEntry*)((u8*)self->arcInfo + self->arcInfo->fileEntryOffset);
            self->stringTable = (const char*)((u8*)self->arcInfo + self->arcInfo->stringTableOffset);
            self->expandSizes = nullptr;

            u8 compressedFiles = 0;
            NaviJKRFileEntry* fileEntry = self->fileEntries;
            for (int i = 0; i < self->arcInfo->numFileEntries; i++) {
                u8 flag = fileEntry->flagsAndNameOffset >> 24;
                if (flag & 1) {
                    compressedFiles |= (flag & 4);
                }
                fileEntry++;
            }

            if (compressedFiles != 0) {
                int align = fn_801E2F8C(alignment);
                self->expandSizes = (u32*)fn_80159BE0(self->arcInfo->numFileEntries << 2, align, self->heap);
                if (self->expandSizes == nullptr) {
                    fn_80159CB4(JKRHeap_sSystemHeap, self->arcInfo);
                    self->mountMode = 0;
                    goto cleanup;
                }
                memset(self->expandSizes, 0, self->arcInfo->numFileEntries << 2);
            }
            self->dataOffset = mem->dataOffset + mem->size;
        }
    }
cleanup:
    if (mem != nullptr) {
        fn_80159CB4(JKRHeap_sSystemHeap, mem);
    }
    if (self->mountMode == 0) {
        if (self->dvdFile != nullptr) {
            delete (VDvdFile*)self->dvdFile;
        }
        return 0;
    }
    return 1;
}
#pragma pop

#pragma pop

inline void* JKRAllocFromHeap(void* heap, u32 size, int alignment) {
    return fn_80159BE0(size, alignment, heap);
}

inline void* JKRDvdToMainRam(s32 entryNum, u8* dst, int expandSwitch, u32 dstSize, void* heap, int allocDirection, u32 offset, int* outCompression, u32* outSize) {
    return fn_80164A10(entryNum, dst, expandSwitch, dstSize, (int)heap, allocDirection, offset, (int)outCompression, (int)outSize);
}

extern "C" u32 fn_80163390(s32, u32, u32, void*, int, s32, u8**);
#pragma push
#pragma use_lmw_stmw off
extern "C" void* fn_80162F58(NaviJKRDvdArchive* self, NaviJKRFileEntry* fileEntry, u32* pSize) {
    struct VDvdArchive {
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
        virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
        virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
        virtual void setExpandSize(NaviJKRFileEntry*, u32);
        virtual u32 getExpandSize(NaviJKRFileEntry*);
    };
    u32 sizeRef;
    u8* data;

    if (pSize == nullptr) {
        pSize = &sizeRef;
    }

    u32 flags = fileEntry->flagsAndNameOffset >> 24;
    int compression;
    if (!(flags & 4)) {
        compression = 0;
    } else if (flags & 128) {
        compression = 2;
    } else {
        compression = 1;
    }

    if (fileEntry->data == nullptr) {
        u32 size = fn_80163390(self->entryNum, self->dataOffset + fileEntry->dataOffset, fileEntry->size, self->heap, compression, self->compression, &data);
        *pSize = size;
        if (size == 0) {
            return nullptr;
        }
        fileEntry->data = data;
        if (compression == 2) {
            ((VDvdArchive*)self)->setExpandSize(fileEntry, *pSize);
        }
    } else if (compression == 2) {
        *pSize = ((VDvdArchive*)self)->getExpandSize(fileEntry);
    } else {
        *pSize = fileEntry->size;
    }

    return fileEntry->data;
}
#pragma pop

extern "C" u32 fn_80163188(s32 entryNum, u32 offset, u32 size, void* dst, u32 dstSize, s32 mode, s32 arcMode);
extern "C" void fn_8015A580(void* dst, void* src, u32 size);
#pragma use_lmw_stmw off
extern "C" void* fn_80163080(NaviJKRDvdArchive* archive, void* dst, s32 dstSize, NaviJKRFileEntry* entry, u32* outSize) {
    struct Obj {
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
        virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
        virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
        virtual void v16();
        virtual u32 getExpandSize(NaviJKRFileEntry* entry);
    };
    u32 size = entry->size;
    u32 flags = entry->flagsAndNameOffset >> 24;
    s32 mode;
    if (!(flags & 4)) {
        mode = 0;
    } else if (flags & 0x80) {
        mode = 2;
    } else {
        mode = 1;
    }
    if (entry->data == NULL) {
        dstSize = (s32)((u32)dstSize & ~0x1f);
        size = fn_80163188(archive->entryNum, archive->dataOffset + entry->dataOffset, entry->size, dst, dstSize, mode,
                           archive->compression);
    } else {
        if (mode == 2) {
            u32 expandSize = ((Obj*)archive)->getExpandSize(entry);
            if (expandSize != 0) {
                size = expandSize;
            }
        }
        if (size > (u32)dstSize) {
            size = dstSize;
        }
        fn_8015A580(dst, entry->data, size);
    }
    if (outSize != NULL) {
        *outSize = size;
    }
    return dst;
}

// JKRDvdArchive.cpp's strings
static char sDvdArchiveFile[] = "JKRDvdArchive.cpp";
static char sDvdArchiveNotForSzp[] = "Sorry, not applied for SZP archive.\n";
static char sDvdArchiveBadSequence[] = "??? bad sequence\n";
static char sDvdArchiveNotSzp[] = "Sorry, not applied SZP archive.\n";

#pragma use_lmw_stmw off
extern "C" u32 fn_80163188(s32 entryNum, u32 offset, u32 size, void* dst, u32 dstSize, s32 fileMode, s32 archiveMode) {
    u32 alignedSize;
    u32 alignedDstSize;
    alignedSize = (size + 0x1f) & ~0x1f;
    alignedDstSize = dstSize & ~0x1f;
    switch (archiveMode) {
    case 0:
        switch (fileMode) {
        case 0:
            if (alignedSize > alignedDstSize) {
                alignedSize = alignedDstSize;
            }
            JKRDvdToMainRam(entryNum, (u8*)dst, 0, alignedSize, NULL, 1, offset, NULL, NULL);
            DCInvalidateRange(dst, alignedSize);
            return alignedSize;
        case 1:
        case 2: {
            u8 headerBuffer[64];
            u32 readSize;
            u32 expandSize;
            u8* header = (u8*)(((u32)headerBuffer + 0x1f) & ~0x1f);
            JKRDvdToMainRam(entryNum, header, 2, 0x20, NULL, 1, offset, NULL, NULL);
            DCInvalidateRange(header, 0x20);
            expandSize = (u32)header[4] << 24 | (u32)header[5] << 16 | (u32)header[6] << 8 | header[7];
            readSize = (expandSize + 0x1f) & ~0x1f;
            if (readSize > alignedDstSize) {
                readSize = alignedDstSize;
            }
            JKRDvdToMainRam(entryNum, (u8*)dst, 1, readSize, NULL, 1, offset, NULL, NULL);
            DCInvalidateRange(dst, readSize);
            return expandSize;
        }
        }
    case 2:
        if (size > alignedDstSize) {
            size = alignedDstSize;
        }
        JKRDvdToMainRam(entryNum, (u8*)dst, 1, size, NULL, 1, offset, NULL, NULL);
        DCInvalidateRange(dst, size);
        return size;
    case 1:
        fn_8011C9EC(sDvdArchiveFile, 0x289, "%s", sDvdArchiveNotForSzp);
    default:
        fn_8011C9EC(sDvdArchiveFile, 0x28d, "%s", sDvdArchiveBadSequence);
        return 0;
    }
}
#pragma use_lmw_stmw reset

#pragma use_lmw_stmw off
extern "C" u32 fn_80163390(s32 entryNum, u32 offset, u32 size, void* heap, int fileMode, s32 archiveMode, u8** outBuffer) {
    u32 alignedSize;
    alignedSize = (size + 0x1f) & ~0x1f;
    switch (archiveMode) {
    case 0:
        switch (fileMode) {
        case 0: {
            u8* buffer = (u8*)JKRAllocFromHeap(heap, alignedSize, 0x20);
            JKRDvdToMainRam(entryNum, buffer, 0, alignedSize, NULL, 1, offset, NULL, NULL);
            DCInvalidateRange(buffer, alignedSize);
            *outBuffer = buffer;
            return alignedSize;
        }
        case 1:
        case 2: {
            u8 headerBuffer[64];
            u8* buffer;
            u32 expandSize;
            u8* header = (u8*)(((u32)headerBuffer + 0x1f) & ~0x1f);
            JKRDvdToMainRam(entryNum, header, 2, 0x20, NULL, 1, offset, NULL, NULL);
            DCInvalidateRange(header, 0x20);
            expandSize = (u32)header[4] << 24 | (u32)header[5] << 16 | (u32)header[6] << 8 | header[7];
            buffer = (u8*)JKRAllocFromHeap(heap, expandSize, 0x20);
            JKRDvdToMainRam(entryNum, buffer, 1, expandSize, NULL, 1, offset, NULL, NULL);
            DCInvalidateRange(buffer, expandSize);
            *outBuffer = buffer;
            return expandSize;
        }
        }
    case 2: {
        u8* buffer = (u8*)JKRAllocFromHeap(heap, alignedSize, 0x20);
        JKRDvdToMainRam(entryNum, buffer, 1, size, NULL, 1, offset, NULL, NULL);
        DCInvalidateRange(buffer, size);
        *outBuffer = buffer;
        return alignedSize;
    }
    case 1:
        fn_8011C9EC(sDvdArchiveFile, 0x2f2, "%s", sDvdArchiveNotSzp);
    default:
        fn_8011C9EC(sDvdArchiveFile, 0x2f6, "%s", sDvdArchiveBadSequence);
        return 0;
    }
}
#pragma use_lmw_stmw reset

extern "C" void DCInvalidateRange(void*, u32);
extern "C" void* fn_80164A10(s32, void*, int, u32, int, int, u32, int, int);
extern "C" u32 fn_801635B4(NaviJKRDvdArchive* self, void* data) {
    u32* sizes = self->expandSizes;
    if (sizes == 0) return ((NaviArchiveSizeOps*)self)->getSize(data);
    NaviJKRFileEntry* entry = (NaviJKRFileEntry*)fn_801615C4();
    if (!entry) return -1;
    if (!((entry->flagsAndNameOffset >> 24) & 4)) return ((NaviArchiveSizeOps*)self)->getSize(data);
    u32 size = ((NaviArchiveSizeOps*)self)->getExpandSize(entry);
    if (size) return size;
    u32 buffer[16];
    u8* header = (u8*)(((u32)buffer + 31) & ~31);
    fn_80164A10(self->entryNum, header, 2, 32, 0, 1, self->dataOffset + entry->dataOffset, 0, 0);
    DCInvalidateRange(header, 32);
    size = (header[4] << 24) | (header[5] << 16) | (header[6] << 8) | header[7];
    ((NaviArchiveSizeOps*)self)->setExpandSize(entry, size);
    return size;
}

#pragma use_lmw_stmw reset
extern "C" u8 fn_801638F8(void*, void*);
extern "C" char lbl_80298158[];
extern "C" u8* fn_801636F8(u8* p, void* a, void* b) {
    u8 ok;
    fn_80160C34(p, a, 4);
    *(void**)p = lbl_80298158;
    *(void**)(p + 0x60) = b;
    ok = fn_801638F8(p, a);
    if (!ok) {
        return p;
    }
    *(u32*)(p + 0x2c) = 0x52415243;
    *(int*)(p + 0x28) = *(int*)(p + 0x54) + *(int*)(*(u8**)(p + 0x48) + 4);
    JSUPtrList_prepend(JKRFileLoader_sVolumeList, p + 0x18);
    p[0x30] = 1;
    return p;
}

extern "C" void* fn_801637A8(NaviJKRCompArchive* archive, s16 deleting) {
    struct Obj {
        virtual void destroy(int deleting);
    };
    if (archive != NULL) {
        archive->vtable = lbl_80298158;
        if (archive->arcInfo != NULL) {
            NaviJKRFileEntry* entry = archive->fileEntries;
            for (u32 i = 0; i < archive->arcInfo->numFileEntries; i++) {
                if (!((entry->flagsAndNameOffset >> 24) & 0x10) && entry->data != NULL) {
                    JKRHeap_free(entry->data, (int)archive->heap);
                }
                entry++;
            }
            JKRHeap_free(archive->arcInfo, (int)archive->heap);
            archive->arcInfo = NULL;
        }
        Obj* block = (Obj*)archive->aramBlock;
        if (block != NULL) {
            if (block != NULL) {
                block->destroy(1);
            }
        }
        if (archive->expandSizes != NULL) {
            JKRHeap_free(archive->expandSizes, 0);
            archive->expandSizes = NULL;
        }
        Obj* file = (Obj*)archive->dvdFile;
        if (file != NULL) {
            if (file != NULL) {
                file->destroy(1);
            }
        }
        fn_80166FC4(JKRFileLoader_sVolumeList, archive->volumeLink);
        archive->isMounted = FALSE;
        fn_80160CDC(archive, 0);
        if (deleting > 0) {
            fn_8015AB1C(archive);
        }
    }
    return archive;
}

#pragma use_lmw_stmw off
#pragma dont_inline on
extern "C" void* fn_80163E7C(NaviJKRCompArchive* self, NaviJKRFileEntry* fileEntry, u32* pSize) {
    struct VDvdArchive {
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
        virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
        virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
        virtual void setExpandSize(NaviJKRFileEntry*, u32);
        virtual u32 getExpandSize(NaviJKRFileEntry*);
    };
    u32 sizeRef;
    unsigned int size = fileEntry->size;
    u32 fileSize = size;
    u32 flags = fileEntry->flagsAndNameOffset >> 24;
    int compression;
    if (!(flags & 4)) {
        compression = 0;
    } else if (flags & 128) {
        compression = 2;
    } else {
        compression = 1;
    }

    if (!pSize) {
        pSize = &sizeRef;
    }
    if (!fileEntry->data) {
        if (flags & 0x10) {
            fileEntry->data = self->memData + fileEntry->dataOffset;
            *pSize = size;
        } else if (flags & 0x20) {
            u8* data;
            *pSize = fn_801627E4(fileEntry->dataOffset + *(u32*)((u8*)self->aramBlock + 0x14) - self->memDataSize, fileEntry->size, self->heap, compression, &data);
            fileEntry->data = data;
            if (compression == 2) {
                ((VDvdArchive*)self)->setExpandSize(fileEntry, *pSize);
            }
        } else if (flags & 0x40) {
            u8* data;
            u32 result = fn_80163390(self->entryNum, self->dataOffset + fileEntry->dataOffset, fileEntry->size, self->heap, compression, self->compression, &data);
            if (pSize) {
                *pSize = result;
            }
            fileEntry->data = data;
            if (compression == 2) {
                ((VDvdArchive*)self)->setExpandSize(fileEntry, *pSize);
            }
        }
    } else if (pSize) {
        *pSize = fileSize;
    }
    return fileEntry->data;
}
#pragma dont_inline reset
#pragma use_lmw_stmw reset

extern "C" char lbl_802980A8[];
extern "C" char lbl_802980BC[];
#pragma use_lmw_stmw off
#pragma dont_inline on
extern "C" void* fn_8016400C(NaviJKRCompArchive* archive, void* dst, u32 dstSize, NaviJKRFileEntry* entry, u32* outSize) {
    struct Obj {
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
        virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
        virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
        virtual void v16();
        virtual u32 getExpandSize(NaviJKRFileEntry* entry);
    };
    u32 size = 0;
    u32 fileSize = entry->size;
    u32 alignedSize = (fileSize + 0x1f) & ~0x1f;
    u32 flags = entry->flagsAndNameOffset >> 24;
    s32 mode;
    if (!(flags & 4)) {
        mode = 0;
    } else if (flags & 0x80) {
        mode = 2;
    } else {
        mode = 1;
    }
    if (entry->data != NULL) {
        if (mode == 2) {
            u32 expandSize = ((Obj*)archive)->getExpandSize(entry);
            if (expandSize != 0) {
                fileSize = expandSize;
            }
        }
        if (fileSize > dstSize) {
            fileSize = dstSize;
        }
        fn_8015A580(dst, entry->data, fileSize);
        size = fileSize;
    } else if (flags & 0x10) {
        size = fn_80161D1C(archive->memData + entry->dataOffset, alignedSize, dst, dstSize & ~0x1f, mode);
    } else if (flags & 0x20) {
        size = fn_80162724(entry->dataOffset + *(u32*)((u8*)archive->aramBlock + 0x14) - archive->memDataSize, alignedSize, dst,
                           dstSize & ~0x1f, mode);
    } else if (flags & 0x40) {
        size = fn_80163188(archive->entryNum, archive->dataOffset + entry->dataOffset, alignedSize, dst, dstSize & ~0x1f, mode,
                           archive->compression);
    } else {
        fn_8011C9EC(lbl_802980A8, 0x308, "%s", lbl_802980BC);
    }
    if (outSize != NULL) {
        *outSize = size;
    }
    return dst;
}
#pragma dont_inline reset
#pragma use_lmw_stmw reset

extern "C" void fn_801641A8(u8* p) {
    if (*(void**)(p + 0x44) != NULL && p[0x3c] != 1) {
        u8* entry = *(u8**)(p + 0x4c);
        for (u32 i = 0; i < *(u32*)(*(u8**)(p + 0x44) + 8); i++) {
            u8 flags = *(u32*)(entry + 4) >> 24;
            if (*(void**)(entry + 0x10) != NULL) {
                if ((flags & 0x10) == 0) {
                    JKRHeap_free(*(void**)(entry + 0x10), *(s32*)(p + 0x38));
                }
                *(void**)(entry + 0x10) = NULL;
            }
        }
    }
}

extern "C" BOOL fn_8016424C(u8* a, void* b) {
    u8* p = (u8*)fn_801615C4();
    if (p == NULL) {
        return 0;
    }
    if ((*(u32*)(p + 4) >> 24 & 0x10) == 0) {
        JKRHeap_free(b, *(s32*)(a + 0x38));
    }
    *(u32*)(p + 0x10) = 0;
    return 1;
}

extern "C" char lbl_802980D0[];
#pragma use_lmw_stmw off
#pragma opt_propagation off
extern "C" u32 fn_801642C0(const NaviJKRCompArchive* self, const void* resource) {
    if (self->expandSizes == NULL) {
        return ((NaviArchiveSizeOps*)self)->getSize((void*)resource);
    }
    NaviJKRFileEntry* fileEntry = (NaviJKRFileEntry*)fn_801615C4();
    if (fileEntry == NULL) {
        return -1;
    }
    u32 flags = fileEntry->flagsAndNameOffset >> 24;
    if ((flags & 4) == 0) {
        return ((NaviArchiveSizeOps*)self)->getSize((void*)resource);
    }
    if (flags & 0x10) {
        u8* header = (u8*)resource;
        return (header[4] << 24) | (header[5] << 16) | (header[6] << 8) | header[7];
    }
    u8 buf[64];
    u8* bufPtr = (u8*)(((u32)buf + 31) & ~31);
    if (flags & 0x20) {
        fn_8015E1F4((void*)(fileEntry->dataOffset + *(u32*)((u8*)self->aramBlock + 0x14)), (u32)bufPtr, sizeof(buf) / 2, 0, 0, 0, -1, NULL);
        DCInvalidateRange(bufPtr, sizeof(buf) / 2);
    } else if (flags & 0x40) {
        s32 offset = self->dataOffset;
        offset += fileEntry->dataOffset;
        fn_80164A10(self->entryNum, bufPtr, 2, sizeof(buf) / 2, 0, 1, offset, 0, 0);
        DCInvalidateRange(bufPtr, sizeof(buf) / 2);
    } else {
        fn_8011C9EC(lbl_802980A8, 943, "%s", lbl_802980D0);
    }
    u32 expandSize = (bufPtr[4] << 24) | (bufPtr[5] << 16) | (bufPtr[6] << 8) | bufPtr[7];
    ((NaviArchiveSizeOps*)self)->setExpandSize(fileEntry, expandSize);
    return expandSize;
}
#pragma opt_propagation reset
#pragma use_lmw_stmw reset

extern "C" void* fn_801615C4(void);
extern "C" void JKRHeap_free(void*, int);
extern "C" void* fn_80160D88(void*, char*, void*);
extern void fn_80166B70(void* p, int r4);
extern void fn_8015D0B8(void* p, int r4);
extern void fn_8015AB1C(void* p);
extern void fn_801BE368(void* p);
extern void fn_801BDDBC(void* p, void* p2, int r5);
extern "C" u32 fn_801C7C6C(u32 r4, void* p);
extern "C" void JSUPtrList_append(u32 r3, void* p);
extern "C" void fn_801CA1E4(void* p);
extern void JKRDisposer_construct(void);
extern void fn_80166B58(void* p, void* p2);
extern "C" void fn_80164644(u8* p) {
    *(u8**)(p + 0x98) = p;
    fn_801BE368(p + 0x1c);
    fn_801BE368(p + 0x34);
    fn_801BDDBC(p + 0xc0, p + 0xe0, 1);
    fn_801BDDBC(p + 0x9c, p + 0xbc, 1);
    *(u32*)(p + 0xf4) = 0;
    *(u32*)(p + 0x50) = 0;
    *(u32*)(p + 0x58) = 0;
}

extern "C" u8 fn_801646B0(u8* p, u32 r4) {
    if (p[0x18] == 0) {
        u32 result = fn_801C7C6C(r4, p + 0x5c);
        p[0x18] = (result != 0);
        
        if (p[0x18] != 0) {
            JSUPtrList_append((u32)lbl_802EE2EC, p + 0xe4);
            fn_801CA1E4(p + 0x5c);
        }
    }
    return p[0x18];
}

extern u32 fn_801C7BF8(u32 r4, void* p);
extern "C" u8 fn_80164728(u8* p, u32 r4) {
    if (p[0x18] == 0) {
        u32 result = fn_801C7BF8(r4, p + 0x5c);
        p[0x18] = (result != 0);
        
        if (p[0x18] != 0) {
            JSUPtrList_append((u32)lbl_802EE2EC, p + 0xe4);
            fn_801CA1E4(p + 0x5c);
        }
    }
    return p[0x18];
}

extern "C" void fn_801647A0(u8* p) {
    if (p[0x18]) {
        if (fn_801C7D34(p + 0x5c)) {
            p[0x18] = 0;
            fn_80166FC4(lbl_802EE2EC, p + 0xe4);
        } else {
            fn_8011C9EC(lbl_802981A8, 0xd5, lbl_802FE368, lbl_802981B8);
        }
    }
}

extern "C" u32 fn_801648EC(u8* p);
extern "C" void fn_80164940(void* a, u8* b);
extern "C" u32 fn_801C027C(void);
extern "C" int fn_801C7F7C(void* p, u32 a, u32 b, u32 c, void* cb, int flags);
extern "C" u32 fn_80164820(u8* p, u32 r4, u32 r5, u32 r6) {
    u32 ret;
    fn_801BE3A0(p + 0x1c);
    if (*(u32*)(p + 0xf4) != 0) {
        fn_801BE47C(p + 0x1c);
        return -1;
    }
    *(u32*)(p + 0xf4) = fn_801C027C();
    ret = -1;
    if (fn_801C7F7C(p + 0x5c, r4, r5, r6, (void*)fn_80164940, 2) != 0) {
        ret = fn_801648EC(p);
    }
    *(u32*)(p + 0xf4) = 0;
    fn_801BE47C(p + 0x1c);
    return ret;
}

extern "C" int fn_801648E4(void) {
    return -1;
}

extern "C" u32 fn_801648EC(u8* p) {
    u32 v;
    fn_801BE3A0(p + 0x1c);
    fn_801BDEE4(p + 0xc0, &v, 1);
    *(u32*)(p + 0xf4) = 0;
    fn_801BE47C(p + 0x1c);
    return v;
}

extern "C" void fn_80164940(void* a, u8* b) {
    fn_801BDE1C(*(u8**)(b + 0x3c) + 0xc0, a, 0);
}

extern "C" int fn_801C7D34(void*);
extern "C" void fn_80166FC4(void*, void*);
extern "C" void fn_8011C9EC(const char*, int, const char*, ...);
extern "C" char lbl_802EE2EC[];
extern "C" char lbl_802981A8[];
extern "C" char lbl_802981B8[];
extern "C" char lbl_802FE368[];
extern "C" void fn_801BE3A0(void*);
extern "C" void fn_801BDEE4(void*, void*, int);
extern "C" void fn_801BE47C(void*);
extern "C" void fn_801BDE1C(void*, void*, int);
extern "C" u32 fn_80164970(u8* p) { return *(u32*)(p + 0x90); }
extern "C" int fn_801C7D34(void*);
extern "C" void fn_80166FC4(void*, void*);
extern "C" void fn_8011C9EC(const char*, int, const char*, ...);
extern "C" char lbl_802EE2EC[];
extern "C" char lbl_802981A8[];
extern "C" char lbl_802981B8[];
extern "C" char lbl_802FE368[];
extern "C" void fn_801BE3A0(void*);
extern "C" void fn_801BDEE4(void*, void*, int);
extern "C" void fn_801BE47C(void*);
extern "C" void fn_801BDE1C(void*, void*, int);
