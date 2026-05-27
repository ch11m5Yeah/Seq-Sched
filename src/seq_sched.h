#ifndef _SEQ_SCHED_H_
#define _SEQ_SCHED_H_
#ifdef __cplusplus
extern "C" {
#endif
#include <stdint.h>
#include "dlist.h"
typedef uint32_t tick_t;
typedef enum {
    TASK_IDLE, TASK_BUSY
} task_state_t;
typedef struct _task {
    int             id;
    tick_t          last_run;
    tick_t          interval;
    task_state_t    state;
    void            (*func)(void);
    
} task_t;

int task_init(task_t* task,tick_t interval, void (*func)(void));

typedef enum {
    SS_IDLE, SS_BUSY
} ss_state_t;
typedef struct _seq_sched {
    ss_state_t  state;
    dlist_t     task_list;
    tick_t      (*tick_get_func)(void);
} seq_sched_t;

#define SS_MALLOC(name, len) NODES_MALLOC(name, len)
int ss_init(seq_sched_t* ss, int len, uint8_t* buf, tick_t (*tick_get_func)(void));
int ss_task_add(seq_sched_t* ss, task_t* task);
int ss_task_remove(seq_sched_t* ss, task_t* task);
int ss_run(seq_sched_t* ss);
int ss_start(seq_sched_t* ss);
int ss_stop(seq_sched_t* ss);
#ifdef __cplusplus
}
#endif
#endif