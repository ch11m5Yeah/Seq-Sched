#include "seq_sched.h"


int task_init(task_t* task,tick_t interval, void (*func)(void)) {
    task->func = func;
    task->interval = interval;
    task->state = TASK_IDLE;
    return 0;
}

int ss_init(seq_sched_t* ss, int len, uint8_t* buf, tick_t (*tick_get_func)(void)) {
    dlist_init(&(ss->task_list), len, buf);
    ss->tick_get_func = tick_get_func;
    return 0;
}

int ss_task_add(seq_sched_t* ss, task_t* task) {
    node_idx_t node_temp = 0;
    dlist_push_front(&(ss->task_list), (void*)task, &node_temp);
    tick_t tick = ss->tick_get_func();
    task->last_run = tick;
    task->id = node_temp;
    task->state = TASK_BUSY;
    return 0;
}

int ss_task_remove(seq_sched_t* ss, task_t* task) {
    node_idx_t node = (node_idx_t)(task->id);
    dlist_erase(&(ss->task_list), node, NULL);
    task->state = TASK_IDLE;
    return 0;
}

int ss_run(seq_sched_t* ss) {
    node_idx_t cur = 0;
    dlist_t* list_ptr = &(ss->task_list);
    if (ss->state == SS_IDLE) return 1;
    dlist_foreach(list_ptr, cur) {
        void* data = NULL;
        dlist_get_at(list_ptr, cur, &data);
        task_t* task = (task_t*)data;
        tick_t now = ss->tick_get_func();
        if (task->interval + task->last_run <= now) {
            task->func();
            task->last_run = now;
        }
    }
    return 0;
}

int ss_start(seq_sched_t* ss) {
    ss->state = SS_BUSY;
    return 0;
}

int ss_stop(seq_sched_t* ss) {
    ss->state = SS_IDLE;
    return 0;
}
