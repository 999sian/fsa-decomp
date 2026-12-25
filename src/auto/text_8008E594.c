// Code of main that had no source file yet.
// split_file divides it into the game's real files (file_status shows its range).

#include "dolphin/os.h"

extern "C" void __ct__10JSUPtrListFb(void* self, bool doInitialize);
extern "C" void* __register_global_object(void* object, void* destructor, void* registration);
extern "C" void __construct_array(void* ptr, void* ctor, void* dtor, u32 size, u32 n);
extern "C" void fn_8008E750(void);
extern "C" void fn_8008E714(void);
extern "C" void fn_8008E6F8(void);
extern "C" void fn_8008E6A4(void);
extern char JUTGamePad_mPadList[];
extern char lbl_804BA498[];
extern char JUTGamePad_mPadButton[];
extern char JUTGamePad_mPadMStick[];
extern char JUTGamePad_mPadSStick[];
extern char JUTGamePadLongPress_sPatternList[];
extern char lbl_804BA4A4[];
extern OSTime lbl_8053A948;

extern "C" void fn_8008E594(void)
{
    __ct__10JSUPtrListFb(JUTGamePad_mPadList, 0);
    __register_global_object(JUTGamePad_mPadList, (void*)fn_8008E750, lbl_804BA498);
    __construct_array(JUTGamePad_mPadButton, (void*)fn_8008E714, NULL, 0x30, 4);
    __construct_array(JUTGamePad_mPadMStick, (void*)fn_8008E6F8, NULL, 0x10, 4);
    __construct_array(JUTGamePad_mPadSStick, (void*)fn_8008E6F8, NULL, 0x10, 4);
    lbl_8053A948 = (OSTime)(OS_TIMER_CLOCK / 60) * 30;
    __ct__10JSUPtrListFb(JUTGamePadLongPress_sPatternList, 0);
    __register_global_object(JUTGamePadLongPress_sPatternList, (void*)fn_8008E6A4, lbl_804BA4A4);
}
