#ifndef TIME_MOVE_EVENT_H
#define TIME_MOVE_EVENT_H

/* Event-list entries keep two completion bits and a link at byte 28. */
enum TimeMoveEventOffset {
    TIME_MOVE_EVENT_LIST = 0x140,
    TIME_MOVE_EVENT_FLAGS = 12,
    TIME_MOVE_EVENT_NEXT = 28
};
enum TimeMoveEventFlag {
    TIME_MOVE_EVENT_FLAG_FIRST = 1,
    TIME_MOVE_EVENT_FLAG_SECOND = 2
};
#endif
