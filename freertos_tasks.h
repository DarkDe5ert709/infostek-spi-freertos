#ifndef FREERTOS_TASKS_H
#define FREERTOS_TASKS_H
void MasterSendTask(void *argument);
void MasterReceiveTask(void *argument);
void SlaveSendTask(void *argument);
void SlaveReceiveTask(void *argument);
#endif