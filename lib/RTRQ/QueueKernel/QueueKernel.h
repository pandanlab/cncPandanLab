#ifndef QUEUEKERNEL_H
#define QUEUEKERNEL_H

#include <stdint.h>
#include <stdbool.h>
#include "../Node/Node.h"

#define KERNELQUEUE_MAX 64

typedef struct {
    Node *node;
} dataQueueKernel;

typedef struct QueueKernel QueueKernel;

typedef struct {
    bool (*isEmpty)(QueueKernel *self);
    bool (*isFull)(QueueKernel *self);
    void (*inCallback)(QueueKernel *self, Node *node);
    dataQueueKernel (*outCallback)(QueueKernel *self);
} QueueKernel_vtable;

typedef struct QueueKernel {
    const QueueKernel_vtable *vtable; 
    dataQueueKernel registerQueue[KERNELQUEUE_MAX];
    uint8_t front;
    uint8_t rear;
} QueueKernel;

extern QueueKernel queueKernel;

#endif