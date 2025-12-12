// QueueGcode.h
#ifndef QUEUE_GCODE_H
#define QUEUE_GCODE_H

#include <stdlib.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define QUEUE_GCODE_SIZE 16
#define FLAG_G 0
#define FLAG_X 1
#define FLAG_Y 2
#define FLAG_Z 3
#define FLAG_M 4
#define FLAG_S 5
#define FLAG_F 6

typedef struct 
{
    int G;
    float X;
    float Y;
    float Z;
    int M;
    int S;
    int F;
    uint8_t flags;
}ItemGcode;

typedef struct {
    ItemGcode queueGcode[QUEUE_GCODE_SIZE];
    int front;
    int rear;
}OBJQueueGcode;

typedef struct {
    int (*isEmpty)(OBJQueueGcode *self);
    int (*isFull)(OBJQueueGcode *self);
    void (*addData)(OBJQueueGcode *self, ItemGcode data);
    ItemGcode (*getData)(OBJQueueGcode *self);
}OBJHandleQueueGcode;


void setFlags(uint8_t *flags, uint8_t index,uint8_t setValue);
uint8_t getFlags(uint8_t *flags, uint8_t index);

extern OBJQueueGcode queueGcode;
extern OBJHandleQueueGcode handle_queueGcode;

#ifdef __cplusplus
}
#endif

#endif
