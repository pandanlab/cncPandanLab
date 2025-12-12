#include "../RTRQ/EnvService.h"
#include <Arduino.h>

void SerialWrite(void *data, size_t size) {
    Serial.write((uint8_t*)data, size);
}


void SerialRead() {
    while (Serial.available()) {
        char c = Serial.read();
        Kernel.set(&serviceCM.nodeRead,&c);
    }
}

//SERVICE ZONE
static void startService() {
    Serial.begin(9600);
    Kernel.registerLoop(&queueCallLoop, SerialRead);
    Kernel.registerEvent(&serviceCM.nodeWrite,SerialWrite);
}

static void initService(){
}

OBJServiceSerial serviceSerial = {
    .init = initService,
    .start = startService
};