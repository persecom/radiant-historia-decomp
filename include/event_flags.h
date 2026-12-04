#ifndef EVENT_FLAGS_H
#define EVENT_FLAGS_H
/* Event bits are followed by a thread wait queue in memory. */
enum EventWaitMode {
    EVENT_WAIT_ALL = 0,
    EVENT_WAIT_ANY = 1
};
#endif
