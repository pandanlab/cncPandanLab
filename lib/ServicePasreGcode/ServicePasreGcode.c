#include "../RTRQ/EnvService.h"
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>
#include "QueueGcode/QueueGcode.h"

static uint8_t indexLine = 0;
static char arrayLine[50];

void parseGcode(char Line[]) {
    float X = 0, Y = 0, Z = 0; 
    int G = 0, M = 0, F = 0, S=0;
    uint8_t flags = 0;
    int i = 0;
    while (Line[i] != '\0') {
        if (isalpha(Line[i])) {
            char code = Line[i];
            i++;
            char numberBuffer[32];
            int j = 0;
            while (Line[i] != '\0' && !isalpha(Line[i]) && j < sizeof(numberBuffer)-1) {
                numberBuffer[j++] = Line[i++];
            }
            numberBuffer[j] = '\0';
            double value = atof(numberBuffer);
            switch (code) {
                case 'G': G = (int)value; setFlags(&flags,FLAG_G,1);break;
                case 'M': M = (int)value; setFlags(&flags,FLAG_M,1);break;
                case 'F': F = (int)value; setFlags(&flags,FLAG_F,1);break;
                case 'S': S = (int)value; setFlags(&flags,FLAG_S,1);break;
                case 'X': X =      value; setFlags(&flags,FLAG_X,1);break;
                case 'Y': Y =      value; setFlags(&flags,FLAG_Y,1);break;
                case 'Z': Z =      value; setFlags(&flags,FLAG_Z,1);break;
            }
        } else {
            i++;
        }
    }

    ItemGcode temp = {
        .G = G,
        .X = X,
        .Y = Y,
        .Z = Z,
        .M = M,
        .F = F,
        .S = S,
        .flags = flags
    };

    handle_queueGcode.addData(&queueGcode,temp);
}

bool isGCode(const char *cmd) {
    if (cmd == NULL) return false;

    // Bỏ khoảng trắng đầu
    while (*cmd == ' ' || *cmd == '\t') cmd++;

    int len = strlen(cmd);
    if (len == 0) return false;

    // Ký tự đầu phải là G, M hoặc T
    char c = toupper(cmd[0]);
    if (c != 'G' && c != 'M' && c != 'T') return false;

    // Ký tự tiếp theo phải là số
    if (!isdigit(cmd[1])) return false;

    // Các ký tự tiếp theo phải nằm trong tập cho phép
    for (int i = 2; cmd[i] != '\0'; i++) {
        char ch = cmd[i];
        if (!(isalnum(ch) || ch == ' ' || ch == '.' || ch == '-' || ch == '+')) {
            return false; // gặp ký tự lạ → không phải G-code
        }
    }

    return true;
}



static void getLine(void *data, size_t size){
    char temp;
    memcpy(&temp,data,size);
    if(temp == '\n'){
        if(isGCode(arrayLine)){
            parseGcode(arrayLine);
        }
        else{
            uint8_t temp = 0;
            Kernel.set(&servicePlanner.showPositon,&temp);
        }
        indexLine = 0;
        memset(arrayLine, 0, sizeof(arrayLine));
    }
    else if(temp == '\r'){
        return;
    }
    else{
        arrayLine[indexLine] = temp;
        indexLine++;
    }
}


static void startService(){
    Kernel.registerEvent(&serviceCM.nodeRead,getLine);
}

static void initService(){
    
}

OBJServicePasreGcode serviceParseGcode = {
    .init = initService,
    .start = startService
};