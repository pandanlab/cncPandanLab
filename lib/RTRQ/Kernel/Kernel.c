#include "Kernel.h"
#include <string.h>

static inline void unclock(Node *node){
    node->statusNode = 0;
}

static inline void clock(Node *node){
    node->statusNode = 1;
}

static inline void trigger(Node *node){
    for(int i=0; i<node->indexFunc;i++) {
        node->listFunc[i](node->ptrData,node->sizeData);
    }
    unclock(node);
}

static void linkData(Node *node,void *data,size_t sizeData){
    node->ptrData = data;
    node->sizeData = sizeData;
}

static void linkCallback(Node *node, void *listFunc,size_t size_listFunc){
    node->listFunc = listFunc;
    node->size_listFunc = (uint8_t)size_listFunc;
}


static void set(Node *node, void *data){
    if(node->statusNode == 0){
        clock(node);
        memcpy(node->ptrData,data,node->sizeData);
        for(int i=0; i<node->indexFunc;i++) {
            node->listFunc[i](node->ptrData,node->sizeData);
        }
        unclock(node);
    }
    
}

static void setKernel(Node *node, void *data){
    if(node->statusNode == 0){
        clock(node);
        memcpy(node->ptrData,data,node->sizeData);
        queueKernel.vtable->inCallback(&queueKernel,node);
    }
}

static void get(Node *node, void *data){
    memcpy(data, node->ptrData, node->sizeData);
}

static void registerFuncCall(Node *node,funcCallBack func){
    if(node->indexFunc<node->size_listFunc){
        node->listFunc[node->indexFunc] = func;
        node->indexFunc++;
    }
}


static void setCallLoop(OBJQueueCallLoop *self,FuncCallLoop func){
    if(self->limit<NUMBER_CALLLOOP){
        self->listCallLoop[self->limit] = func;
        self->limit++;
    }
}




OBJKernel Kernel = {
    .linkCallBack = linkCallback,
    .linkData = linkData,
    .set = set,
    .setKernel = setKernel,
    .trigger = trigger,
    .get = get,
    .registerEvent = registerFuncCall,
    .registerLoop = setCallLoop,
    .unclock = unclock,
    .clock = clock,
};


OBJQueueCallLoop queueCallLoop = {
    .listCallLoop = {0},
    .index = 0,
    .limit = 0
};
