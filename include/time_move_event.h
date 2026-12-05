#ifndef TIME_MOVE_EVENT_H
#define TIME_MOVE_EVENT_H

/* Event-list entries keep two completion bits and a link at byte 28. */
/* _feelist.csv records supply three halfwords to each linked field-event entry. */
enum TimeMoveFieldEventOffset {
    TIME_MOVE_FIELD_EVENT_LIST = 0x134,
    TIME_MOVE_FIELD_EVENT_FLAGS = 4,
    TIME_MOVE_FIELD_EVENT_NEXT = 16,
    TIME_MOVE_FIELD_EVENT_FLAG_BASE = 0x19f
};
enum TimeMoveEventOffset {
    TIME_MOVE_EVENT_COUNT = 61,
    TIME_MOVE_EVENT_BYTES = 0x20,
    TIME_MOVE_EVENT_LIST = 0x140,
    TIME_MOVE_EVENT_FLAGS = 12,
    TIME_MOVE_EVENT_NEXT = 28
};
enum TimeMoveEventFlag {
    TIME_MOVE_EVENT_FLAG_FIRST = 1,
    TIME_MOVE_EVENT_FLAG_SECOND = 2
};
#endif
