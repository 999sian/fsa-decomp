// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x800d0844-0x800d0910 (1 functions). split_file divides it into the game's real files.

void fn_800D0844(void)
{
    extern unsigned char g_naviQuizHIO[];
    extern unsigned char lbl_802891CC[];
    extern unsigned char lbl_80288B18[];
    extern unsigned char lbl_802C5740[];
    extern float lbl_80300F30;
    extern float lbl_80300F34;
    extern void fn_800D07FC(void);
    extern void __register_global_object(void*, void*, void*);
    unsigned int* src;
    unsigned int* dst;

    *(void**)g_naviQuizHIO = lbl_802891CC;
    g_naviQuizHIO[4] = -1;
    *(unsigned int*)(g_naviQuizHIO + 8) = 0;
    g_naviQuizHIO[0x11] = 10;
    g_naviQuizHIO[0x10] = 0;
    *(float*)(g_naviQuizHIO + 0xc) = lbl_80300F30;
    g_naviQuizHIO[0x12] = 10;
    *(float*)(g_naviQuizHIO + 0x14) = lbl_80300F34;
    __register_global_object(g_naviQuizHIO, fn_800D07FC, lbl_802C5740);

    src = (unsigned int*)(lbl_80288B18 + 0x58c);
    dst = (unsigned int*)(lbl_80288B18 + 0x5b0);
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
    dst[4] = src[4];
    dst[5] = src[5];
    dst[6] = src[6];
    dst[7] = src[7];
    dst[8] = src[8];
}
