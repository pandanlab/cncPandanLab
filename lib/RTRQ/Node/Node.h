#ifndef NODE_H
#define NODE_H

#include "stdlib.h"
#include "stdint.h"

typedef void (*funcCallBack)(void *prtData, size_t size);

typedef struct{
    void *ptrData;
    size_t sizeData;
    uint8_t indexFunc;
    uint8_t size_listFunc;
    funcCallBack *listFunc;
    uint8_t statusNode;
} Node;

Node createNode();


#endif