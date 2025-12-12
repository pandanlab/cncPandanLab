#include "RTRQ.h"

static inline void kernel_tickQueue(void)
{
    const QueueKernel_vtable *vtable = queueKernel.vtable;
    if(!vtable->isEmpty(&queueKernel)) {
        dataQueueKernel task = queueKernel.vtable->outCallback(&queueKernel);
        Kernel.trigger(task.node);
    }
}

static inline void kernel_tickLoop(void)
{
    uint8_t idx = queueCallLoop.index;
    uint8_t limit = queueCallLoop.limit;

    if (idx < limit) {
        queueCallLoop.listCallLoop[idx]();
        queueCallLoop.index = idx + 1;
    } else {
        queueCallLoop.index = 0;
    }
}


void kernel_init(void) {
    serviceCM.init();   
    serviceSerial.init();
    serviceParseGcode.init();
    servicePlanner.init();
}

void kernel_start(void){
    serviceCM.start();
    serviceSerial.start();
    serviceParseGcode.start();
    servicePlanner.start();
}


OBJRTRQ RTRQ = {
    .Init      = kernel_init,
    .Start     = kernel_start,
    .TickQueue = kernel_tickQueue,
    .TickLoop  = kernel_tickLoop
};