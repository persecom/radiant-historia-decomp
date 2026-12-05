#ifndef OS_IRQ_STACK_H
#define OS_IRQ_STACK_H
/* Guard words at the high and low ends of the DTCM IRQ stack. */
#define OS_IRQ_STACK_HIGH_GUARD 0xfddb597dU
#define OS_IRQ_STACK_LOW_GUARD 0x7bf9dd5bU
enum { OS_IRQ_STACK_HIGH_GUARD_OFFSET = 0x3f7c, OS_IRQ_STACK_TOP_OFFSET = 0x3f80 };
/* ARM9 interrupt master-enable and source-enable register layout. */
enum { OS_IRQ_MASTER_ENABLE_REGISTER = 0x04000208, OS_IRQ_ENABLE_OFFSET = 8, OS_IRQ_REQUEST_OFFSET = 0xc };
/* OS commands occupy payload bits 8 and above in PXI messages. */
enum { OS_FIFO_COMMAND_SHIFT = 8 };
#endif
