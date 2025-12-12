#include "QueueGcode.h"

// Kiểm tra hàng đợi rỗng
static int isEmpty(OBJQueueGcode *self)
{
    return (self->front == self->rear);
}

// Kiểm tra hàng đợi đầy
static int isFull(OBJQueueGcode *self)
{
    // Nếu rear + 1 == front (vòng tròn) thì đầy
    return ((self->rear + 1) % QUEUE_GCODE_SIZE == self->front);
}

// Thêm phần tử mới vào queue
static void addData(OBJQueueGcode *self, ItemGcode data)
{
    if (isFull(self)) {
        // Hàng đợi đầy, bạn có thể xử lý lỗi tại đây (in ra, bỏ qua, ghi đè, ...)
        // printf("Queue full, cannot add data!\n");
        return;
    }

    self->queueGcode[self->rear] = data;
    self->rear = (self->rear + 1) % QUEUE_GCODE_SIZE;
}

// Lấy phần tử ra khỏi queue
static ItemGcode getData(OBJQueueGcode *self)
{
    ItemGcode empty = {0};

    if (isEmpty(self)) {
        // printf("Queue empty, cannot get data!\n");
        return empty;
    }

    ItemGcode data = self->queueGcode[self->front];
    self->front = (self->front + 1) % QUEUE_GCODE_SIZE;
    return data;
}


void setFlags(uint8_t *flags, uint8_t index, uint8_t setValue) {
    if (setValue) {
        *flags |= (1 << index);
    } else {
        *flags &= ~(1 << index);
    }
}

uint8_t getFlags(uint8_t *flags, uint8_t index) {
    return ((*flags >> index) & 0x01);
}

OBJQueueGcode queueGcode = {
    .front = 0,
    .rear = 0
};

OBJHandleQueueGcode handle_queueGcode = {
    .isEmpty  = isEmpty,
    .isFull = isFull,
    .addData  = addData,
    .getData  = getData
};