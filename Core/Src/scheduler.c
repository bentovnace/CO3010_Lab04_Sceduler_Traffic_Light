#include "scheduler.h"

struct Node listData[SCH_MAX_TASKS];
int32_t head = -1;
int32_t freeHead = -1;

enum ErrorCode Error_code_G = INIT;

void resetNodeData(int32_t index)
{
    listData[index].task.pTask = NULL;
    listData[index].task.Delay = 0;
    listData[index].task.Period = 0;
    listData[index].task.RunMe = 0;
    listData[index].task.TaskID = 0;
    listData[index].next = -1;
}

void initFreeList(void)
{
    for (int32_t i = 0; i < SCH_MAX_TASKS - 1; ++i)
    {
        listData[i].next = i + 1;
    }
    listData[SCH_MAX_TASKS - 1].next = -1;
}

void List_init(void)
{
    head = -1;
    freeHead = 0;
    initFreeList();
}

uint8_t List_isEmpty(void)
{
    return head == -1;
}

int32_t List_getFreeIndex(void)
{
    if (freeHead == -1)
    {
        return -1;
    }
    int32_t idx = freeHead;
    freeHead = listData[freeHead].next;
    return idx;
}

void List_freeIndex(int32_t index)
{
    resetNodeData(index);
    listData[index].next = freeHead;
    freeHead = index;
}

void List_insert(int32_t idx)
{
    if (head == -1)
    {
        if (listData[idx].task.Delay == 0)
        {
            listData[idx].task.RunMe = 1;
        }
        head = idx;
        listData[idx].next = -1;
        return;
    }

    int32_t current = head;
    int32_t previous = -1;

    while (current != -1)
    {
        if (listData[current].task.Delay >= listData[idx].task.Delay)
        {
            if (listData[idx].task.Delay == 0)
            {
                listData[idx].task.RunMe = 1;
            }
            listData[idx].next = current;

            if (previous == -1)
            {
                head = idx;
            }
            else
            {
                listData[previous].next = idx;
            }

            listData[current].task.Delay -= listData[idx].task.Delay;

            if (listData[current].task.Delay == 0)
            {
                listData[current].task.RunMe = 1;
            }
            return;
        }

        listData[idx].task.Delay -= listData[current].task.Delay;
        previous = current;
        current = listData[current].next;
    }

    if (listData[idx].task.Delay == 0)
    {
        listData[idx].task.RunMe = 1;
    }
    listData[previous].next = idx;
    listData[idx].next = -1;
}

void List_removeHead(void)
{
    if (head == -1)
    {
        Error_code_G = ERROR_SCH_EMPTY_LIST_CAN_NOT_REMOVED;
        return;
    }

    int32_t newHead = listData[head].next;
    head = newHead;
}

void SCH_Init(void)
{
    List_init();
    Error_code_G = INIT;
}

void SCH_Update(void)
{
    if (List_isEmpty())
    {
        return;
    }

    if (listData[head].task.Delay > 0)
    {
        --listData[head].task.Delay;
    }

    if (listData[head].task.Delay == 0)
    {
        listData[head].task.RunMe = 1;
    }
}

void SCH_Dispatch_Tasks(void)
{
    if (List_isEmpty())
    {
        SCH_Go_To_Sleep();
        return;
    }

    int32_t current = head;

    if (listData[current].task.RunMe == 1)
    {
        void (*taskPtr)(void) = listData[current].task.pTask;

        listData[current].task.RunMe = 0;

        List_removeHead();

        if (listData[current].task.Period == 0)
        {
            List_freeIndex(current);
        }
        else
        {
            listData[current].task.Delay = listData[current].task.Period;
            List_insert(current);
        }

        taskPtr();
    }

    SCH_Report_Status();

    if (List_isEmpty() || listData[head].task.RunMe == 0)
    {
        SCH_Go_To_Sleep();
    }
}

uint32_t SCH_Add_Task(void (*pFunction)(), uint32_t DELAY, uint32_t PERIOD)
{
    int32_t idx = List_getFreeIndex();

    if (idx == -1)
    {
        Error_code_G = ERROR_SCH_EXCEED_MAX_TASK;
        return RETURN_ADD_ERROR;
    }

    listData[idx].task.pTask  = pFunction;
    listData[idx].task.Delay  = DELAY;
    listData[idx].task.Period = PERIOD;
    listData[idx].task.RunMe  = 0;
    listData[idx].task.TaskID = idx;

    List_insert(idx);

    return (uint32_t)idx;
}

uint8_t SCH_Delete_Task(uint32_t taskID)
{
    if (List_isEmpty())
    {
        Error_code_G = ERROR_SCH_EMPTY_LIST_CAN_NOT_DELETE;
        return RETURN_ERROR;
    }

    int32_t current  = head;
    int32_t previous = -1;

    while (current != -1)
    {
        if (listData[current].task.TaskID == (int32_t)taskID)
        {
            int32_t next = listData[current].next;

            if (next != -1)
            {
                listData[next].task.Delay += listData[current].task.Delay;

                if (listData[next].task.Delay == 0)
                {
                    listData[next].task.RunMe = 1;
                }
            }

            if (previous == -1)
            {
                List_removeHead();
            }
            else
            {
                listData[previous].next = next;
            }

            List_freeIndex(current);
            return RETURN_NORMAL;
        }

        previous = current;
        current  = listData[current].next;
    }

    Error_code_G = ERROR_SCH_TASK_NOT_FOUND;
    return RETURN_ERROR;
}

void SCH_Report_Status(void)
{

}

void SCH_Go_To_Sleep(void)
{
    HAL_SuspendTick();
    HAL_PWR_EnterSLEEPMode(PWR_MAINREGULATOR_ON, PWR_SLEEPENTRY_WFI);
    HAL_ResumeTick();
}
