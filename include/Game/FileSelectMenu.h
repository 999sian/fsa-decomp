#ifndef GAME_FILE_SELECT_MENU_H
#define GAME_FILE_SELECT_MENU_H

#include "types.h"
#include "JSystem/J2D/J2DPane.h"
#include "Game/PaneState.h"

enum { FILE_SELECT_SAVE_SIZE = 3 * 0xc8 }; // the three save files, as written to the memory card

// FileSelectMenu::mState; indexes the handler table lbl_804AFD70.
enum FileSelectState {
    FILE_SELECT_COPY_TRANSITION = 0x14,
    FILE_SELECT_COPY_CONFIRM = 0x1b, // yes/no buttons after the destination file was chosen
    FILE_SELECT_ERASE_WRITE = 0x21, // waits for the memory card after a file was erased
    FILE_SELECT_ERASE_FILE = 0x22,  // plays the erase animation, then resets the file
    FILE_SELECT_ERASE_COMPLETE = 0x23,
    FILE_SELECT_ERASE_CONFIRM = 0x25 // "erase this file?" yes/no buttons
};

// The save file selection screen.
struct FileSelectMenu {
    /* 0x000 */ u8 unk_000[0x4];
    /* 0x004 */ J2DPane* mPanelScreen;       // file panels and the message box
    /* 0x008 */ J2DPane* mMainScreen;        // files, buttons and the prompt at the top
    /* 0x00C */ u8 unk_00C[0x14 - 0xC];
    /* 0x014 */ PaneState* mInfoPanes[3];    // battle and adventure panels of the selected file
    /* 0x020 */ PaneState* mMessageBoxPane;  // shown instead of them when mMessageFiles has the file's bit
    /* 0x024 */ PaneState* mButtonPanes[4];  // start, copy, erase, back
    /* 0x034 */ PaneState* mCursorPane;
    /* 0x038 */ PaneState* mFilePanes[3];
    /* 0x044 */ PaneState* mFileTitlePanes[3];
    /* 0x050 */ PaneState* mFileCursorPane;
    /* 0x054 */ PaneState* mPromptPane;
    /* 0x058 */ PaneState* mPane58;
    /* 0x05C */ void* mSaveFiles;            // FILE_SELECT_SAVE_SIZE bytes
    /* 0x060 */ u8 unk_060[4];
    /* 0x064 */ f32 mFileTitleOffsets[3];
    /* 0x070 */ f32 mFileOffsets[3];
    /* 0x07C */ s32 unk_07C;
    /* 0x080 */ s32 mMessageId;
    /* 0x084 */ s32 mPromptId;
    /* 0x088 */ u8 unk_088[0xA0 - 0x88];
    /* 0x0A0 */ s32 mCursorFile;
    /* 0x0A4 */ s32 mSelectedFile;
    /* 0x0A8 */ s32 unk_0A8;
    /* 0x0AC */ s32 unk_0AC;
    /* 0x0B0 */ s32 mPromptTimer;            // frames until the prompt closes by itself, -1: none
    /* 0x0B4 */ s32 unk_0B4;
    /* 0x0B8 */ u32 unk_0B8[8];
    /* 0x0D8 */ s16 mFrame;                  // frames since the current animation began
    /* 0x0DA */ s16 mCursorFrame;
    /* 0x0DC */ s16 unk_0DC;
    /* 0x0DE */ s16 unk_0DE;
    /* 0x0E0 */ JUtility::TColor mButtonWhite;
    /* 0x0E4 */ JUtility::TColor mButtonBlack;
    /* 0x0E8 */ u8 unk_0E8[0x110 - 0xE8];
    /* 0x110 */ u8 mState;
    /* 0x111 */ u8 unk_111;
    /* 0x112 */ u8 mPreviousState;
    /* 0x113 */ u8 unk_113;
    /* 0x114 */ u8 mCursorButton;
    /* 0x115 */ u8 mMessageFiles;            // one bit per file
    /* 0x116 */ u8 unk_116;
    /* 0x117 */ u8 unk_117;
    // Each pane's own alpha, scaled by the alpha of the PaneState it fades with.
    /* 0x118 */ u8 mFileTitleAlphas[13];
    /* 0x125 */ u8 mFileAlphas[13];
    /* 0x132 */ u8 mPanelAlphas[81];
    /* 0x183 */ u8 mPanelFrontAlphas[19];
    /* 0x196 */ u8 mMessageBoxAlphas[9];
    /* 0x19F */ u8 mButtonAlphas[4];
    /* 0x1A3 */ u8 unk_1A3;
    /* 0x1A4 */ u8 unk_1A4[3];
    /* 0x1A7 */ u8 unk_1A7;
    /* 0x1A8 */ s32 unk_1A8;
};

#endif
