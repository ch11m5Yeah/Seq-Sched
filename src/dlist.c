#include "dlist.h"


static int _free_list_push_front(dlist_t* list, node_idx_t node) {
#if USE_ERROR_CODE == 1
    if (list->free_len < 0 || list->free_len >= list->max_len) return 1;
#endif
    node_idx_t first_node = list->nodes[list->free_head].next;
#if USE_ERROR_CODE == 1
    if (list->nodes[node].is_free == 1) return 2;
#endif
    list->nodes[node].next = first_node;
    list->nodes[node].is_free = 1;
    list->nodes[list->free_head].next = node;
    list->free_len += 1;
    return 0;
}

static int _free_list_pop_front(dlist_t* list, node_idx_t* node) {
#if USE_ERROR_CODE == 1
    if (list->free_len <= 0 || list->free_len > list->max_len) return 1;
#endif
    node_idx_t first_node = list->nodes[list->free_head].next;
    node_idx_t second_node = list->nodes[first_node].next;
    list->nodes[first_node].is_free = 0;
    *node = first_node;
    list->nodes[list->free_head].next = second_node;
    list->free_len -= 1;
    return 0;
}

// Used List Methods

static int _used_list_push_front(dlist_t* list, node_idx_t node) {
#if USE_ERROR_CODE == 1
    if (list->used_len < 0 || list->used_len >= list->max_len) return 1;
#endif
    node_idx_t first_node = list->nodes[list->used_head].next;
    list->nodes[node].next = first_node;
    list->nodes[node].prev = list->nodes[first_node].prev;
    list->nodes[first_node].prev = node;
    list->nodes[list->used_head].next = node;
    list->used_len += 1;
    return 0;
}

static int _used_list_pop_front(dlist_t* list, node_idx_t* node) {
#if USE_ERROR_CODE == 1
    if (list->used_len <= 0 || list->used_len > list->max_len) return 1;
#endif
    node_idx_t first_node = list->nodes[list->used_head].next;
    node_idx_t second_node = list->nodes[first_node].next;
    *node = first_node;
    list->nodes[list->used_head].next = second_node;
    list->nodes[second_node].prev = list->nodes[first_node].prev;
    list->used_len -= 1;
    return 0;
}

static int _used_list_erase(dlist_t* list, node_idx_t node) {
#if USE_ERROR_CODE == 1
    if (list->used_len <= 0 || list->used_len > list->max_len) return 1;
#endif
    node_idx_t prev_node = list->nodes[node].prev;
    node_idx_t next_node = list->nodes[node].next;

    list->nodes[prev_node].next = next_node;
    list->nodes[next_node].prev = prev_node;
    return 0;
}

int dlist_init(dlist_t* list, int max_len, uint8_t* nodes) {
    // Init the Nodes
    list->free_head = max_len;
    list->free_len = 0;
    list->used_head = max_len + 1;
    list->used_len = 0;
    list->max_len = max_len;
    list->nodes = (dlist_node_t*)nodes;
    list->nodes[list->free_head].next = list->free_head;
    list->nodes[list->used_head].prev = list->used_head;
    list->nodes[list->used_head].next = list->used_head;
    for (int i = 0; i < max_len; i ++) {
        list->nodes[i].data = NULL;
        list->nodes[i].index = i;
        list->nodes[i].is_free = 0;
        list->nodes[i].next = NODE_NULL;
        list->nodes[i].prev = NODE_NULL;
        int error = _free_list_push_front(list, i);
    #if USE_ERROR_CODE == 1
        if (error) {
            return error;
        }
    #endif
    }
   
    return 0;
}

int dlist_empty(dlist_t* list) {
    return list->used_len == 0;
}

int dlist_length(dlist_t* list) {
    return list->used_len;
}

int dlist_push_front(dlist_t* list, void* data, node_idx_t* node) {
#if USE_ERROR_CODE == 1
    if (list->used_len < 0 || list->used_len >= list->max_len) return 1;
#endif
    node_idx_t node_tmp = 0;
    _free_list_pop_front(list, &node_tmp);
    list->nodes[node_tmp].data = data;
    *node = node_tmp;
    _used_list_push_front(list, node_tmp);
    return 0;
}

int dlist_pop_front(dlist_t* list, void** data) {
#if USE_ERROR_CODE == 1
    if (list->used_len <= 0 || list->used_len > list->max_len) return 1;
#endif
    node_idx_t node = 0;
    _used_list_pop_front(list, &node);
    if (data != NULL) {
        *data = list->nodes[node].data;
    } 
    _free_list_push_front(list, node);
    return 0;
}

int dlist_erase(dlist_t* list, node_idx_t node, void** data) {
#if USE_ERROR_CODE == 1
    if (list->used_len <= 0 || list->used_len > list->max_len) return 1;
#endif
    _used_list_erase(list, node);
    if (data != NULL) {
        *data = list->nodes[node].data;
    }
    _free_list_push_front(list, node);
    return 0;
}

int dlist_get_at(dlist_t* list, node_idx_t node, void** data) {
#if USE_ERROR_CODE == 1
    if (list->nodes[node].is_free == 1) return 1;
    if (data == NULL) return 2;
#endif
    *data = list->nodes[node].data;
    return 0;
}