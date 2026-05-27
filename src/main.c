#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include "seq_sched.h"
tick_t get_tick_ms(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (tick_t)(ts.tv_sec * 1000 + ts.tv_nsec / 1000000);
}

// 三个测试任务
void task1_func(void) {
    static int count = 0;
    printf("[Task1] 执行次数: %d, tick: %u\n", ++count, get_tick_ms());
}

void task2_func(void) {
    static int count = 0;
    printf("[Task2] 执行次数: %d, tick: %u\n", ++count, get_tick_ms());
}

void task3_func(void) {
    static int count = 0;
    printf("[Task3] 执行次数: %d, tick: %u\n", ++count, get_tick_ms());
}

int main(void) {
    // 1. 创建调度器
    seq_sched_t sched;
    // 节点池：假设最多支持 10 个任务，每个 dlist_node_t 大小约为 3*4=12字节（32位）
    // 实际占用考虑对齐，我们分配较大的缓冲区
    #define MAX_TASKS 10
    uint8_t node_pool[sizeof(dlist_node_t) * MAX_TASKS];
    tick_t (*tick_func)(void) = get_tick_ms;

    if (ss_init(&sched, MAX_TASKS, node_pool, tick_func) != 0) {
        fprintf(stderr, "调度器初始化失败\n");
        return 1;
    }

    // 2. 创建任务
    task_t t1, t2, t3;
    task_init(&t1, 1000, task1_func);   // 间隔 1 秒
    task_init(&t2, 2000, task2_func);   // 间隔 2 秒
    task_init(&t3, 500,  task3_func);   // 间隔 0.5 秒

    // 3. 添加任务
    if (ss_task_add(&sched, &t1) != 0) { printf("添加 task1 失败\n"); return 1; }
    if (ss_task_add(&sched, &t2) != 0) { printf("添加 task2 失败\n"); return 1; }
    if (ss_task_add(&sched, &t3) != 0) { printf("添加 task3 失败\n"); return 1; }

    // 4. 启动调度器
    ss_start(&sched);

    printf("调度器启动，运行 10 秒后自动停止...\n");
    time_t start = time(NULL);
    while (1) {
        ss_run(&sched);
        usleep(10000);  // 10ms 轮询一次，防止忙等
        if (time(NULL) - start >= 10) break;  // 运行 10 秒
    }

    // 5. 停止并清理（可选）
    ss_stop(&sched);
    printf("调度器停止，演示结束\n");
    return 0;
}