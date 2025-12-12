#ifndef RTRQ_H
#define RTRQ_H

#ifdef __cplusplus
extern "C" {
#endif

#include "EnvKernel.h"
#include "EnvService.h"

typedef struct {
    void (*Init)();
    void (*Start)();
    void (*TickQueue)();
    void (*TickLoop)();
} OBJRTRQ;

extern OBJRTRQ RTRQ;

#ifdef __cplusplus
}
#endif

#endif // KERNEL_H
