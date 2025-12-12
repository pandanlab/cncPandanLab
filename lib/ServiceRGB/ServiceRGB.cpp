#include "../RTRQ/EnvService.h"
#include <Arduino.h>

#define RGB_PINRED   4
#define RGB_PINGREEN 17
#define RGB_PINBLUE  16

// Hàm đổi giá trị RGB 0–255 sang PWM thật trên phần cứng
static inline int invert(int x) {
    return 255 - constrain(x, 0, 255);
}

void handleRBG(char array[]) {
    // --------- Xử lý OFF / ON ---------
    if (strcasecmp(array, "OFF_RGB") == 0) {
        // OFF = tắt = 255
        analogWrite(RGB_PINRED,   255);
        analogWrite(RGB_PINGREEN, 255);
        analogWrite(RGB_PINBLUE,  255);
        return;
    }

    if (strcasecmp(array, "ON_RGB") == 0) {
        // ON = sáng trắng = 0
        analogWrite(RGB_PINRED,   0);
        analogWrite(RGB_PINGREEN, 0);
        analogWrite(RGB_PINBLUE,  0);
        return;
    }

    // --------- Kiểu RGB(255,120,30) ----------
    int r, g, b;
    if (sscanf(array, "RGB(%d,%d,%d)", &r, &g, &b) == 3) {
        analogWrite(RGB_PINRED,   invert(r));
        analogWrite(RGB_PINGREEN, invert(g));
        analogWrite(RGB_PINBLUE,  invert(b));
        return;
    }

    // --------- Kiểu #RRGGBB ----------
    if (array[0] == '#' && strlen(array) == 7) {
        unsigned int rr, gg, bb;

        if (sscanf(array + 1, "%02x%02x%02x", &rr, &gg, &bb) == 3) {
            analogWrite(RGB_PINRED,   invert(rr));
            analogWrite(RGB_PINGREEN, invert(gg));
            analogWrite(RGB_PINBLUE,  invert(bb));
            return;
        }
    }

    // --------- Kiểu Rxxx / Gxxx / Bxxx ----------
    char cmd;
    int val;
    if (sscanf(array, "%c%d", &cmd, &val) == 2) {
        val = constrain(val, 0, 255);

        switch (cmd) {
            case 'R': analogWrite(RGB_PINRED,   invert(val));   break;
            case 'G': analogWrite(RGB_PINGREEN, invert(val));   break;
            case 'B': analogWrite(RGB_PINBLUE,  invert(val));   break;
        }
        return;
    }

    // --------- Không hợp lệ ----------
    Serial.print("Invalid CMD: ");
    Serial.println(array);
}


static void getLine(void *data, size_t size){
    char arrayLine[50];
    memcpy(&arrayLine,data,size);
    handleRBG(arrayLine);
}


//SERVICE ZONE
static char data_nodeHandleRGB[50];
static funcCallBack callback_nodeHandleRGB[1];

static void startService() {
    analogWrite(RGB_PINRED   ,255);
    analogWrite(RGB_PINGREEN ,255);
    analogWrite(RGB_PINBLUE  ,255);
    Kernel.registerEvent(&serviceRGB.node_handleRGB,getLine);
}

static void initService(){
    pinMode(RGB_PINRED,OUTPUT);
    pinMode(RGB_PINGREEN,OUTPUT);
    pinMode(RGB_PINBLUE,OUTPUT);
    Kernel.linkData(&serviceRGB.node_handleRGB,data_nodeHandleRGB,sizeof(data_nodeHandleRGB));
    Kernel.linkCallBack(&serviceRGB.node_handleRGB,callback_nodeHandleRGB,1);
}

OBJServiceRGB serviceRGB = {
    .init = initService,
    .start = startService
};