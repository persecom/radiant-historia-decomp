/* 12 functions from 0x020EFC58 to 0x020F0AEC (main), found by ds-decomp. */
#include "common.h"

extern u8 *data_02160af0;
extern u8 data_02162618[];
extern void linked_list_remove(void *, void *);
extern void func_0210b4cc(void *);
extern void func_0210c5dc(void *);
extern void func_0210b860(void **);

extern void func_020f09d4(void *);
extern void func_020f0984(u32 *);
extern void func_0210da14(void *);
extern void func_0210db10(void *);
extern void func_0210db58(void *);

/* Unlink a model entry, release models below ID 10000, and free the entry. */
void func_020f0984(u32 *modelEntry) {
    linked_list_remove(data_02160af0 + 0x64, modelEntry);
    if (*(u32 *)((u8 *)modelEntry + 0x10) < 0x2710) {
        func_0210b4cc(*(void **)modelEntry);
    }
    if (modelEntry != NULL) {
        func_0210c5dc(modelEntry);
    }
}

/* Remove an entry and its matching resource-list record, then free the entry. */
void func_020f09d4(void *entry)
{
  void *head;
  void *resourceRecord;
  register void *nextRecord;
  linked_list_remove(data_02160af0 + 0x70, entry);
  head = *((void **) data_02162618);
  resourceRecord = head;
  if (head != NULL)
  {
    do
    {
      u16 linkOffset = *((u16 *) (data_02162618 + 0xa));
      void *resource = *((void **) entry);
      head = *((void **) data_02162618);
      nextRecord = (resourceRecord != NULL) ? (*((void **) ((((u8 *) resourceRecord) + linkOffset) + 4))) : (head);
      if ((*((void **) resourceRecord)) == (*((void **) entry)))
      {
        func_0210b860((void **) resourceRecord);
        break;
      }
      resourceRecord = nextRecord;
    }
    while (resourceRecord != NULL);
  }
  if (entry != NULL)
  {
    func_0210c5dc(entry);
  }
}

void func_020f0a58(void) {
}

u32 *func_020f0a5c(s32 modelId) {
    /* Find a loaded model entry by its numeric ID. */
    u8 *modelManager = data_02160af0;
    u32 *modelEntry;
    if (modelManager == NULL) {
        return NULL;
    }
    modelEntry = *(u32 **)(modelManager + 0x64);
    while (modelEntry != NULL) {
        if (*(s32 *)((u8 *)modelEntry + 0x10) == modelId) {
            return modelEntry;
        }
        modelEntry = *(u32 **)((u8 *)modelEntry + 0x4c);
    }
    return NULL;
}

u32 *func_020f0aa4(s32 instanceId) {
    /* Find a scene model instance by its numeric ID. */
    u8 *modelManager = data_02160af0;
    u32 *instance;
    if (modelManager == NULL) {
        return NULL;
    }
    instance = *(u32 **)(modelManager + SCENE_MODEL_INSTANCE_LIST);
    while (instance != NULL) {
        if (*(s32 *)((u8 *)instance + SCENE_MODEL_INSTANCE_ID) == instanceId) {
            return instance;
        }
        instance = *(u32 **)((u8 *)instance + 0x54);
    }
    return NULL;
}

