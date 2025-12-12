#ifndef SERVICE_CM_H
#define SERVICE_CM_H

#include "../../RTRQ/EnvKernel.h"

typedef struct OBJServiceCM
{
    void(*init)();
    void(*start)();
    void (*log)(const char* format, ...) ;
    Node nodeRead;
    Node nodeWrite;
}OBJServiceCM;


extern OBJServiceCM serviceCM;

#endif