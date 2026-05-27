#ifndef _DLIST_H_
#define _DLIST_H_

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>
#include <stddef.h>

#ifndef MAX_DLIST_LEN
#define MAX_DLIST_LEN (64)
#endif

#define NODE_NULL (-1)

#ifndef USE_ERROR_CODE
#define USE_ERROR_CODE 1
#endif

typedef int         node_idx_t;
typedef struct _dlist_node {
    void*           data;
    node_idx_t      index;
    node_idx_t      prev;
    node_idx_t      next;
    uint8_t         is_free;
} dlist_node_t;

typedef struct _dlist {
    node_idx_t      free_head;
    int             free_len;
    node_idx_t      used_head;
    int             used_len;
    int             max_len;
    dlist_node_t*   nodes;
} dlist_t;
#define NODES_MALLOC(name, len) uint8_t name[sizeof(dlist_node_t)*(len + 2)]
#define dlist_foreach(list, cur) \
    for (cur = list->nodes[list->used_head].next; cur != list->used_head; cur = list->nodes[cur].next)


int dlist_init(dlist_t* list, int max_len, uint8_t* nodes);
int dlist_empty(dlist_t* list);
int dlist_push_front(dlist_t* list, void* data, node_idx_t* node);
int dlist_pop_front(dlist_t* list, void** data);
int dlist_erase(dlist_t* list, node_idx_t node, void** data);
int dlist_get_at(dlist_t* list, node_idx_t node, void** data);
#ifdef __cplusplus
}
#endif
#endif