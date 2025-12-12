#ifndef SERVICE_PASRE_GCODE_H
#define SERVICE_PASRE_GCODE_H

#include "../RTRQ/EnvKernel.h"

typedef struct {
    void (*init)();
    void (*start)();

} OBJServicePasreGcode;


extern OBJServicePasreGcode serviceParseGcode;

#endif