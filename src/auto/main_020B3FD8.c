/* 34 functions from 0x020B34D0 to 0x020B44CC (main), found by ds-decomp. */
#include "common.h"
#include "shop_item_list.h"
#include "shop_ui.h"
typedef struct { u32 value; u16 id, order; u8 owned; u8 pad[3]; } Entry_020b41b8;
typedef struct { Entry_020b41b8 entries[901], selected; u16 ids[40]; s32 unk_2a98, count, unk_2aa0, filter, unk_2aa8, active; u8 flags; } Work_020b41b8;

extern u8 *func_020b3890(void);
extern u8 *func_020b3fd8(void);
extern void func_020b3a9c(void);
extern void func_02009008(void *, void *, s32);
extern u8 *func_020b4044(void);
extern u8 data_021601e0;

extern u8 *func_02021f10(u8);

extern void func_020b3a9c(void);
extern void func_02009008(void *, void *, s32);
extern u8 *func_020b4044(void);
extern s32 func_020b3f14(u32);
extern void func_020b38c0(s32);
extern void *func_0210c594(u32, u32);
extern u32 data_02155c3c;
extern void func_0210dab0(void *);
extern void func_0210db70(void *);
extern void func_0210dbd0(void *);
extern void func_020b4670(void);
extern void func_020b0cfc(void);
extern void func_020b35e8(void);

u8 *func_020b3fd8(void) {
    return func_020b3880() + 0x96c;
}

extern void func_02008f74(void *, s32, s32);
void func_020b3fec(void) {
    func_02008f74(func_020b3fd8(), 0, 0x2ab8);
}

/* Return the indexed shop entry, or NULL when the index is outside the list. */
u8 *func_020b4008(s32 itemIndex) {
    if (itemIndex >= ((ShopItemList *)func_020b3fd8())->count || itemIndex < 0) {
        return NULL;
    }
    return func_020b3fd8() + itemIndex * SHOP_LIST_ENTRY_BYTES;
}

u8 *func_020b4044(void) {
    return func_020b3fd8() + 0x2a3c;
}

void func_020b4058(s32 itemIndex) {
    /* Copy the indexed shop item into the selection, or clear an invalid selection. */
    if (func_020b4008(itemIndex) != NULL) {
        func_02009008(func_020b4008(itemIndex), func_020b4044(), SHOP_LIST_ENTRY_BYTES);
        return;
    }
    func_02008f74(func_020b4044(), 0, SHOP_LIST_ENTRY_BYTES);
}

/* Find the first shop entry and exclusive end for the requested equipment category. */
void func_020b40a4(s32 equipmentTab, u32 *categoryEnd, u32 *categoryStart) {
    ShopItemList *list;
    s32 index;
    s32 count = 0;
    s32 first = -1;
    s32 category = 0;
    list = (ShopItemList *)func_020b3fd8();
    if (equipmentTab == 0) {
        category = INVENTORY_MENU_IDS_301_424;
    } else if (equipmentTab == 1) {
        category = INVENTORY_MENU_IDS_520_619;
    } else if (equipmentTab == 2) {
        category = INVENTORY_MENU_IDS_701_797;
    }
    for (index = 0; index < list->count; index++) {
        ShopItemEntry *item = (ShopItemEntry *)func_020b4008(index);
        if (item != NULL) {
            s32 itemCategory = func_020b3f14(item->id);
            if (itemCategory != -1 && itemCategory == category) {
                if (first == -1) {
                    first = index;
                }
                count++;
            }
        }
    }
    *categoryEnd = count + first;
    *categoryStart = first;
}

/* Reset shop item-list selection, quantity, and filter, then restore menu record zero. */
void func_020b4150(void) {
    ShopItemList *list = (ShopItemList *)func_020b3fd8();
    u8 *menu = func_020b3890();
    list->flags = 0;
    *(u32 *)&list->unk_2a98 = 0;
    *(u32 *)&list->unk_2aa0 = 0;
    *(u32 *)&list->unk_2aa8 = 0;
    *(u32 *)&list->active = 1;
    *(u32 *)&list->filter = -1;
    *(u32 *)(menu + 0x250) = 0;
    func_020b38c0(0);
}

s32 func_020b4198(u8 *leftItem, u8 *rightItem) {
    /* Compare shop entries by ascending item sort order within a category. */
    s32 comparison = 0;
    u16 rightOrder = ((ShopItemEntry *)rightItem)->order;
    u16 leftOrder = ((ShopItemEntry *)leftItem)->order;
    if (leftOrder > rightOrder) {
        return 1;
    }
    if (leftOrder < rightOrder) {
        comparison = -1;
    }
    return comparison;
}

extern u8 *func_020bd058(u16);
extern s32 func_02022068(u16);
extern u16 func_020bd294(u16);
extern void func_02015a3c(void *,s32,s32,void *);
/* Build buy stock or owned sell items, sorting sell entries within each category. */
u8 *func_020b41b8(s32 mode) {
    ShopItemList *list;
    u8 *itemData;
    register ShopItemEntry *entry;
    register s32 stockIndex;
    s32 entryCount=0,owned;
    u32 categoryEnd,categoryStart;
    list=(ShopItemList *)func_020b3fd8();
    func_02008f74(list,0,SHOP_LIST_ITEMS_BYTES);
    list->active=1;
    if(mode==SHOP_LIST_BUY) {
        if(*((u8 *)func_020b3880()+0x3440)==1) {
            list->flags|=7;
            list->filter=0;
        }
        else if(*((u8 *)func_020b3880()+0x3440)==0){
            list->flags|=8;
            list->filter=3;
        }
        else {
            list->flags|=15;
            list->filter=3;
        }
        for(stockIndex=0;stockIndex<SHOP_STOCK_CAPACITY;stockIndex++){
            if(list->ids[stockIndex]!=0 && func_020b3f14(list->ids[stockIndex])!=-1) {
                itemData=func_020bd058(list->ids[stockIndex]);
                if(itemData && itemData[7]==1) {
                    entry=&list->entries[entryCount];
                    entry->id=list->ids[stockIndex];
                    entry->value=*(u32 *)itemData;
                    entry->owned=0;
                    entryCount++;
                }
            }
        }
        list->count=entryCount;
    }
    else if(mode==SHOP_LIST_SELL) {
        ShopItemEntry *sellEntry;
        s32 itemId;
        categoryEnd=0;
        categoryStart=0;
        list->flags|=15;
        if(list->filter==-1)list->filter=3;
        for(itemId=1;itemId<SHOP_ITEM_ID_LIMIT;itemId++){
            if(func_020b3f14((u16)itemId)!=-1) {
                owned=func_02022068((u16)itemId);
                if(owned) {
                    itemData=func_020bd058((u16)itemId);
                    if(itemData && itemData[7]==1) {
                        sellEntry=&list->entries[entryCount];
                        sellEntry->id=(u16)itemId;
                        sellEntry->value=*(u32 *)itemData>>1;
                        sellEntry->owned=owned;
                        sellEntry->order=func_020bd294((u16)itemId);
                        entryCount++;
                    }
                }
            }
        }
        list->count=entryCount;
        for(stockIndex=0;stockIndex<SHOP_CATEGORY_COUNT;stockIndex++){
            func_020b40a4(stockIndex,&categoryEnd,&categoryStart);
            if((s32)(categoryEnd-categoryStart)>2)func_02015a3c(&list->entries[categoryStart],categoryEnd-categoryStart,SHOP_LIST_ENTRY_BYTES,func_020b4198);
        }
    }
}

u8 *func_020b442c(void) {
    return (u8 *)func_020b3880() + 0x3424;
}

/* Allocate shop state and register its update, scene-render, and panel-render tasks. */
s32 func_020b4440(void) {
    u8 *shop = func_0210c594(SHOP_WORK_BYTES, data_02155c3c);
    *(u32 *)(shop + SHOP_PHASE) = 0;
    *(u32 *)(shop + SHOP_DELAY) = 0;
    *(u32 *)(shop + SHOP_UPDATE_TASK) = (u32)func_020b4670;
    *(u32 *)(shop + SHOP_TASK_PRIORITY) = SHOP_TASK_DEFAULT_PRIORITY;
    func_0210dab0(shop);
    *(u32 *)(shop + SHOP_SCENE_DRAW_TASK) = (u32)func_020b0cfc;
    *(u32 *)(shop + SHOP_SCENE_DRAW_TASK + SHOP_TASK_PRIORITY) = SHOP_TASK_DEFAULT_PRIORITY;
    func_0210db70(shop + SHOP_SCENE_DRAW_TASK);
    *(u32 *)(shop + SHOP_PANEL_DRAW_TASK) = (u32)func_020b35e8;
    *(u32 *)(shop + SHOP_PANEL_DRAW_TASK + SHOP_TASK_PRIORITY) = SHOP_TASK_DEFAULT_PRIORITY;
    func_0210dbd0(shop + SHOP_PANEL_DRAW_TASK);
    *(u32 *)(&data_021601e0 + 4) = (u32)shop;
    return 1;
}

