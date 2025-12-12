#include "QueueKernel.h"
#include <string.h>
#include <stdio.h>

#define QUEUE_MASK (QUEUE_MAX - 1)

static inline bool QueueKernel_isEmpty(QueueKernel *self) {
    return self->front == self->rear;
}

static inline bool QueueKernel_isFull(QueueKernel *self) {
    return ((self->rear + 1) & QUEUE_MASK) == self->front;
}

static inline void QueueKernel_inCallback(
    QueueKernel *self, Node *node) {
    if (QueueKernel_isFull(self))
        return;

    register dataQueueKernel *slot = &self->registerQueue[self->rear];
    slot->node = node;
    self->rear = (self->rear + 1) & QUEUE_MASK;
}

static inline dataQueueKernel QueueKernel_outCallback(QueueKernel *self) {
    static const dataQueueKernel empty = {NULL};
    if (QueueKernel_isEmpty(self))
        return empty;
    const uint8_t idx = self->front;
    self->front = (self->front + 1) & QUEUE_MASK;
    return self->registerQueue[idx];
}

// === Vtable ===
static const QueueKernel_vtable queueKernel_vtable = {
    .isEmpty = QueueKernel_isEmpty,
    .isFull = QueueKernel_isFull,
    .inCallback = QueueKernel_inCallback,
    .outCallback = QueueKernel_outCallback
};

// === Biến toàn cục ===
QueueKernel queueKernel = {
    .vtable = &queueKernel_vtable,
    .front = 0,
    .rear = 0
};
