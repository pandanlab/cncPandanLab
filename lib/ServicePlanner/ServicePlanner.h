#ifndef SERVICE_PLANNER_H
#define SERVICE_PLANNER_H

#include "../RTRQ/EnvKernel.h"

typedef struct{
    double x;
    double y;
    double z;
    long stepx;
    long stepy;
    long stepz;
    uint8_t readBusy;
}OBJCNCMotion;

typedef struct{
    uint8_t activeMotion;
    long deltax;
    long deltay;
    long deltaz;
    uint8_t dirx;
    uint8_t diry;
    uint8_t dirz;
    long maxDelta;
    long errx;
    long erry;
    long errz;
    long currentCount;
    double timer;
}OBJMotionStepper;

typedef struct {
    void (*init)();
    void (*start)();
    Node showPositon;
}OBJServicePlanner;


extern OBJServicePlanner servicePlanner;

#endif 