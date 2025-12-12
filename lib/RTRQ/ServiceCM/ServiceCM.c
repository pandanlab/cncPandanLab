#include "../../RTRQ/EnvService.h"
#include <stdarg.h>
#include <stdio.h>

// Hàm gửi từng ký tự (Serial hoặc Kernel)
void sendChar(char c) {
    Kernel.set(&serviceCM.nodeWrite,&c);
}

// Gửi số nguyên
void sendInt(int num) {
    char buf[12];
    itoa(num, buf, 10);
    for (char* p = buf; *p; p++) sendChar(*p);
}

// Gửi số thực với decimals chữ số thập phân
void sendFloat(double num, int decimals) {
    if (num < 0) {
        sendChar('-');
        num = -num;
    }

    int intPart = (int)num;
    sendInt(intPart);

    if (decimals > 0) {
        sendChar('.');
        double fracPart = num - intPart;
        for (int i = 0; i < decimals; i++) {
            fracPart *= 10;
            int digit = (int)fracPart;
            sendChar('0' + digit);
            fracPart -= digit;
        }
    }
}

// Mini printf mở rộng
static void miniPrintf(const char* format, ...) {
    va_list args;
    va_start(args, format);

    while (*format) {
        if (*format == '%') {
            format++;

            // Xử lý trường hợp %% (in ra %)
            if (*format == '%') {
                sendChar('%');
                format++;
                continue;
            }

            // Mặc định
            int decimals = 2;

            // Kiểm tra định dạng %.Nf
            if (*format == '.') {
                format++;
                decimals = 0;
                while (*format >= '0' && *format <= '9') {
                    decimals = decimals * 10 + (*format - '0');
                    format++;
                }
            }

            switch (*format) {
                case 'd': {
                    int val = va_arg(args, int);
                    sendInt(val);
                    break;
                }
                case 's': {
                    const char* str = va_arg(args, const char*);
                    while (*str) sendChar(*str++);
                    break;
                }
                case 'c': {
                    char c = (char)va_arg(args, int);
                    sendChar(c);
                    break;
                }
                case 'f': {
                    double val = va_arg(args, double);
                    sendFloat(val, decimals);
                    break;
                }
                default:
                    sendChar('%');
                    sendChar(*format);
                    break;
            }
        } else {
            sendChar(*format);
        }
        format++;
    }

    va_end(args);
}


static uint8_t data_nodeRead;
static uint8_t data_nodeWrite;
static funcCallBack CallBack_nodeRead[5];
static funcCallBack CallBack_nodeWrite[5];

static void startService(){
    
}

static void initService(){
    Kernel.linkData(&serviceCM.nodeRead,&data_nodeRead,sizeof(data_nodeRead));
    Kernel.linkCallBack(&serviceCM.nodeRead,CallBack_nodeRead,5);
    Kernel.linkData(&serviceCM.nodeWrite,&data_nodeWrite,sizeof(data_nodeWrite));
    Kernel.linkCallBack(&serviceCM.nodeWrite,CallBack_nodeWrite,5);
}

OBJServiceCM serviceCM = {
    .init = initService,
    .start = startService,
    .log = miniPrintf
};