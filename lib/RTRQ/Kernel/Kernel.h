#ifndef KERNEL_H
#define KERNEL_H

#include "../EnvKernel.h"

#define NUMBER_CALLLOOP 64

typedef void (*FuncCallLoop)();

typedef struct {
    FuncCallLoop listCallLoop[NUMBER_CALLLOOP];
    uint8_t index;
    uint8_t limit;
} OBJQueueCallLoop;

typedef struct
{
    void (*linkData)(Node *node,void *data,size_t sizeData);
    void (*linkCallBack)(Node *node, void *Callback, size_t sizeCallback);
    void (*set)(Node *node, void *prtData);
    void (*setKernel)(Node *node, void *prtData);
    void (*get)(Node *node, void *prtData);
    void (*trigger)(Node *node);
    void (*registerEvent)(Node *node, funcCallBack func);
    void (*registerLoop)(OBJQueueCallLoop *self, FuncCallLoop func);
    void (*unclock)(Node *node);
    void (*clock)(Node *node);
} OBJKernel;

extern OBJKernel Kernel;
extern OBJQueueCallLoop queueCallLoop;

#endif