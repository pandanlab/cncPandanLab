#ifndef SERVICESERIAL_H
#define SERVICESERIAL_H

#include "../RTRQ/EnvKernel.h"

typedef struct
{
    void (*init)();
    void (*start)();
}OBJServiceSerial;

extern OBJServiceSerial serviceSerial;

#endif
