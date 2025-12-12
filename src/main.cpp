#include <Arduino.h>
#include "RTRQ.h"

void setup() {
  RTRQ.Init();
  RTRQ.Start();
}

void loop() {
  RTRQ.TickLoop();
  RTRQ.TickQueue();
}
