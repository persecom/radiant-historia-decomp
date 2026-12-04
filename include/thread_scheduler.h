#ifndef THREAD_SCHEDULER_H
#define THREAD_SCHEDULER_H
/* ARM9 scheduler context and runnable-thread state. */
enum ThreadSchedulerConstants {
    THREAD_CONTEXT_STATE_OFFSET = 0x64,
    THREAD_STATE_READY = 1,
    THREAD_STATE_TERMINATED = 2,
    ARM_PROCESSOR_MODE_IRQ = 0x12
};
#endif
