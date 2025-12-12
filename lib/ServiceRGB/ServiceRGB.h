#ifndef SERVICE_RGB_H
#define SERVICE_RGB_H

#include "../RTRQ/EnvKernel.h"

typedef struct
{
    void (*init)();
    void (*start)();
    Node node_handleRGB;
}OBJServiceRGB;

extern OBJServiceRGB serviceRGB;

#endif
