#ifndef THREAD_SCHEDULER_H
#define THREAD_SCHEDULER_H
/* ARM9 scheduler context and runnable-thread state. */
enum ThreadSchedulerConstants {
    THREAD_CONTEXT_STATE_OFFSET = 0x64,
    THREAD_STATE_READY = 1,
    THREAD_STATE_TERMINATED = 2,
    ARM_PROCESSOR_MODE_IRQ = 0x12
};
/* Thread sleep uses a stack alarm and converts milliseconds to hardware ticks. */
enum ThreadSleepConstant {
    THREAD_SLEEP_ALARM_WORDS = 11, THREAD_SLEEP_ALARM_OFFSET = 0xb0,
    THREAD_SCHEDULER_CURRENT_THREAD_POINTER = 2,
    THREAD_SLEEP_TICK_MULTIPLIER = 0x82ea, THREAD_SLEEP_TICK_SHIFT = 6
};
#endif
