#ifndef GAME_PAL_SCENE_LAYOUT_H
#define GAME_PAL_SCENE_LAYOUT_H

#include "types.h"
#include "Game/RegionalOffsets.h"

#if defined(VERSION_G4SP01)
// In PAL, MsgMgr tracks the destination capacity and formatted string length.
struct PalMessageInfo {
    u32 field_114;
    u32 capacity;
    u32 length;
};
enum { MSG_MGR_SUB = 0x114 + sizeof(PalMessageInfo) };
extern "C" f32 fn_80372A10(char* out, u32 id, u32 capacity, s32 count, char* out2, char* out3);
template <class TextBox>
static inline void formatPaneString(char* text, u32 id, const TextBox* box) {
    fn_80372A10(text, id, *(const u16*)&box->mStringLength, 0, 0, 0);
}
#define FORMAT_PANE_STRING(text, pane, id) formatPaneString(text, id, (J2DTextBox*)(pane))
#else
enum { MSG_MGR_SUB = 0x114 };
#define FORMAT_PANE_STRING(text, pane, id) FormatMessageAndMeasure(text, id, 0, 0, 0)
#endif

enum { MSG_MGR_POS = MSG_MGR_SUB + 0x10, MSG_MGR_FONT = MSG_MGR_POS + 0x30 };

// PAL looks up the pane separately for its length and its buffer.
#define FORMAT_PANE_MESSAGE(pane, id) \
    FORMAT_PANE_STRING(((J2DTextBox*)(pane))->getStringPtr(), pane, id)

#endif
