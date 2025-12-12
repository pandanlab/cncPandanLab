#include "../RTRQ/EnvService.h"
#include "../ServicePasreGcode/QueueGcode/QueueGcode.h"
#include <Arduino.h>
#include <TimerOne.h>

#define mm_to_per 80

#define PINX 2
#define PINY 3
#define PINZ 4

#define DIRX 5
#define DIRY 6
#define DIRZ 7

OBJCNCMotion cncMotion = {
  .x = 0,
  .y = 0,
  .z = 0,
  .stepx = 0,
  .stepy = 0,
  .stepz = 0,
  .readBusy = 0
};

OBJMotionStepper stepperMotion = {  
  .activeMotion = 0,
  .deltax = 0,
  .deltay = 0,
  .deltaz = 0,
  .dirx = 0,
  .diry = 0,
  .dirz = 0,
  .maxDelta = 0,
  .errx =0,
  .erry =0,
  .errz =0,
  .currentCount = 0,
  .timer = 100
};

void onTimerGcode() {
  stepperMotion.currentCount++;
  if(stepperMotion.activeMotion == 1){
    if(stepperMotion.currentCount > stepperMotion.maxDelta){
      stepperMotion.activeMotion = 0;
      delay(10);
      digitalWrite(8,HIGH);
      return;
    }

    long dx = labs(stepperMotion.deltax);
    long dy = labs(stepperMotion.deltay);
    long dz = labs(stepperMotion.deltaz);

    // BRESENHAM + STEP + cập nhật vị trí
    stepperMotion.errx += dx;
    if(stepperMotion.errx >= stepperMotion.maxDelta){
      stepperMotion.errx -= stepperMotion.maxDelta;
      cncMotion.stepx += (stepperMotion.dirx ? 1 : -1);
      digitalWrite(PINX,1);
      delayMicroseconds(10);
      digitalWrite(PINX,0);
      // STEP X PIN
    }

    stepperMotion.erry += dy;
    if(stepperMotion.erry >= stepperMotion.maxDelta){
      stepperMotion.erry -= stepperMotion.maxDelta;
      cncMotion.stepy += (stepperMotion.diry ? 1 : -1);
      // STEP Y PIN
      digitalWrite(PINY,1);
      delayMicroseconds(10);
      digitalWrite(PINY,0);
    }

    stepperMotion.errz += dz;
    if(stepperMotion.errz >= stepperMotion.maxDelta){
      stepperMotion.errz -= stepperMotion.maxDelta;
      cncMotion.stepz += (stepperMotion.dirz ? 1 : -1);
      // STEP Z PIN
      digitalWrite(PINZ,1);
      delayMicroseconds(10);
      digitalWrite(PINZ,0);
    }

    // stepperMotion.timer += 10;
    Timer1.setPeriod(stepperMotion.timer);
  }
}


static void planner(ItemGcode item){
  // tinh delta
  if(getFlags(&item.flags,FLAG_X)) stepperMotion.deltax = (long)((item.X)*mm_to_per) - cncMotion.stepx; else stepperMotion.deltax = 0;
  if(getFlags(&item.flags,FLAG_Y)) stepperMotion.deltay = (long)((item.Y)*mm_to_per) - cncMotion.stepy; else stepperMotion.deltay = 0;
  if(getFlags(&item.flags,FLAG_Z)) stepperMotion.deltaz = (long)((item.Z)*mm_to_per) - cncMotion.stepz; else stepperMotion.deltaz = 0;
  serviceCM.log("deltax : %d  ",stepperMotion.deltax);
  serviceCM.log("deltay : %d  ",stepperMotion.deltay);
  serviceCM.log("deltaz : %d\n",stepperMotion.deltaz);

  //tinh dir
  stepperMotion.dirx = stepperMotion.deltax > 0 ? 1 : 0;
  stepperMotion.diry = stepperMotion.deltay > 0 ? 1 : 0;
  stepperMotion.dirz = stepperMotion.deltaz > 0 ? 1 : 0;

  digitalWrite(DIRX,stepperMotion.dirx);
  digitalWrite(DIRY,stepperMotion.diry);
  digitalWrite(DIRZ,stepperMotion.dirz);

  //tim max 
  stepperMotion.maxDelta = labs(stepperMotion.deltax);
  if (labs(stepperMotion.deltay) > stepperMotion.maxDelta) stepperMotion.maxDelta = labs(stepperMotion.deltay);
  if (labs(stepperMotion.deltaz) > stepperMotion.maxDelta) stepperMotion.maxDelta = labs(stepperMotion.deltaz);

  
  //setup error
  stepperMotion.errx = 0;
  stepperMotion.erry = 0;
  stepperMotion.errz = 0;

  //kich hoat
  stepperMotion.activeMotion = 1;
  stepperMotion.currentCount = 0;
  digitalWrite(8,LOW);
  delay(10);
}

static void handleMode(ItemGcode item){
  if(item.M==1) {
    digitalWrite(9,HIGH);
    delay(2000);
    digitalWrite(9,LOW);
    delay(2000);
  }
}

static void handleUpdate(){
  cncMotion.x = (double)cncMotion.stepx/(double)mm_to_per;
  cncMotion.y = (double)cncMotion.stepy/(double)mm_to_per;
  cncMotion.z = (double)cncMotion.stepz/(double)mm_to_per;
}

static void showPosion(void *data, size_t size){
  handleUpdate();
  serviceCM.log("x: %f, y : %f, z : %f\n",cncMotion.x,cncMotion.y,cncMotion.z);
}

static void getGcode(){
  if(stepperMotion.activeMotion == 0){
    if(!handle_queueGcode.isEmpty(&queueGcode)){
      ItemGcode temp = handle_queueGcode.getData(&queueGcode);
      if(getFlags(&temp.flags,FLAG_G)) {
        planner(temp);
      }
      else if(getFlags(&temp.flags,FLAG_M)){
        handleMode(temp);
      }
    }
  }
}

// SERVICE ZONE
uint8_t data_showPosition;
funcCallBack callback_showPosion[1];

static void startService(){
  Kernel.registerLoop(&queueCallLoop,getGcode);
  Kernel.registerEvent(&servicePlanner.showPositon,showPosion);
  Timer1.initialize(10000);              // 10 ms tick
  Timer1.attachInterrupt(onTimerGcode);  // ISR
}

static void initService(){
  pinMode(PINX,OUTPUT);
  pinMode(PINZ,OUTPUT);
  pinMode(PINY,OUTPUT);
  pinMode(DIRX,OUTPUT);
  pinMode(DIRY,OUTPUT);
  pinMode(DIRZ,OUTPUT);
  pinMode(8,OUTPUT);
  digitalWrite(8,HIGH);
  Kernel.linkData(&servicePlanner.showPositon,&data_showPosition,sizeof(data_showPosition));
  Kernel.linkCallBack(&servicePlanner.showPositon,callback_showPosion,1);
}

OBJServicePlanner servicePlanner = {
  .init  = initService,
  .start = startService
};