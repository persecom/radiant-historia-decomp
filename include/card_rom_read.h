#ifndef CARD_ROM_READ_H
#define CARD_ROM_READ_H

/* Shared card transfer request fields, addressed with their original word widths. */
enum CardReadCommonOffset {
    CARD_READ_SOURCE = 0x4fc, CARD_READ_DESTINATION = 0x500,
    CARD_READ_SIZE = 0x504, CARD_READ_DMA_CHANNEL = 0x508,
    CARD_READ_DMA_OPERATIONS = 0x50c
};
enum CardRomReadOffset {
    CARD_ROM_BASE = 0, CARD_ROM_CACHE_ENABLED = 4,
    CARD_ROM_READ_FUNCTION = 0xc, CARD_ROM_COMPLETION = 0x14,
    CARD_ROM_PROGRESS = 0x18, CARD_ROM_SOURCE = 0x1c,
    CARD_ROM_DESTINATION = 0x20, CARD_ROM_SIZE = 0x24,
    CARD_ROM_TRANSFERRED = 0x28
};
#endif
