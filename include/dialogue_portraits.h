#ifndef DIALOGUE_PORTRAITS_H
#define DIALOGUE_PORTRAITS_H
/* Scheduler task followed by the portrait list and each side's slot selection. */
typedef struct {
    void *updateCallback;
    u32 updatePriority;
    u8 unk_08[0x20];
    void *portraits;
    u8 unk_2c[8];
    u16 leftSlot;
    u16 previousLeftSlot;
    u16 removeLeftSlot;
    u16 rightSlot;
    u16 previousRightSlot;
    u16 removeRightSlot;
} DialoguePortraitManager;
typedef struct {
    u32 unk_00;
    DialoguePortraitManager *manager;
} DialoguePortraitGlobals;
enum DialoguePortraitManagerConstant {
    DIALOGUE_PORTRAIT_MANAGER_BYTES = 0x58,
    DIALOGUE_PORTRAIT_LINK_OFFSET = 0x20,
    DIALOGUE_PORTRAIT_UPDATE_PRIORITY = 0x3f3,
    DIALOGUE_PORTRAIT_NO_SLOT = 0xff
};
#endif
