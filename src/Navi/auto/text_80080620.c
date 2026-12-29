// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x80080620-0x8008065c (1 functions). split_file divides it into the game's real files.

extern char lbl_802C5024[];
extern char lbl_802C5018[];
extern "C" void* __ct__13daNpcYw_HIO_cFv(void* p);
extern "C" void fn_800805AC(void* p, short param_2);
extern "C" void __register_global_object(void* object, void* destructor, void* regmem);
extern "C" void fn_80080620(void) {
    __register_global_object(__ct__13daNpcYw_HIO_cFv(lbl_802C5024), (void*)fn_800805AC, lbl_802C5018);
}
