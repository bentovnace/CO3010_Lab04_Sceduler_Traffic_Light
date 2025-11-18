#ifndef INC_SCHEDULER_H_
#define INC_SCHEDULER_H_

#include "main.h"

typedef struct {
    void (*pTask)(void);
    uint32_t Delay;
    uint32_t Period;
    uint8_t  RunMe;
    uint32_t TaskID;
} sTask;

struct Node {
    sTask task;
    int32_t next;
};

enum ErrorCode {
    INIT,
    ERROR_SCH_EXCEED_MAX_TASK,
    ERROR_SCH_EMPTY_LIST_CAN_NOT_REMOVED,
    ERROR_SCH_EMPTY_LIST_CAN_NOT_DELETE,
    ERROR_SCH_TASK_NOT_FOUND
};

#define RETURN_ERROR 0
#define RETURN_NORMAL 1
#define RETURN_ADD_ERROR UINT32_MAX

#define SCH_MAX_TASKS 40
#define NO_TASK_ID 0

extern struct Node listData[SCH_MAX_TASKS];
extern int32_t head;
extern int32_t freeHead;
extern enum ErrorCode Error_code_G;

// List management functions
void resetNodeData(int32_t index);
void initFreeList(void);
void List_init(void);
int32_t List_getFreeIndex(void);
void List_freeIndex(int32_t index);
uint8_t List_isEmpty(void);
void List_insert(int32_t idx);
void List_removeHead(void);

// Scheduler functions
void SCH_Init(void);
void SCH_Update(void);
void SCH_Dispatch_Tasks(void);
uint32_t SCH_Add_Task(void (*pFunction)(), uint32_t DELAY, uint32_t PERIOD);
uint8_t SCH_Delete_Task(uint32_t taskID);
void SCH_Report_Status(void);
void SCH_Go_To_Sleep(void);

#endif /* INC_SCHEDULER_H_ */
