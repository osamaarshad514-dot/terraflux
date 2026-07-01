#include "tf_cache_internal.h"
#include "core/tf_internal.h"

void tf_lru_init(tf_lru_cache *c, uint32_t capacity)
{
    if (!c) return;
    memset(c, 0, sizeof(*c));
    c->capacity = capacity ? capacity : 8;
}

void tf_lru_clear(tf_lru_cache *c)
{
    tf_lru_node *n, *next;
    if (!c) return;
    for (n = c->head; n; n = next) {
        next = n->next;
        tf_free(n);
    }
    memset(c, 0, sizeof(*c));
}

void tf_lru_touch(tf_lru_cache *c, tf_lru_node *node)
{
    if (!c || !node) return;
    if (c->tail == node) return;
    if (node->prev) node->prev->next = node->next;
    if (node->next) node->next->prev = node->prev;
    if (c->head == node) c->head = node->next;
    node->prev = c->tail;
    node->next = NULL;
    if (c->tail) c->tail->next = node;
    c->tail = node;
    if (!c->head) c->head = node;
}

tf_lru_node *tf_lru_evict_oldest(tf_lru_cache *c)
{
    tf_lru_node *victim;
    if (!c || !c->head) return NULL;
    victim = c->head;
    c->head = victim->next;
    if (c->head) c->head->prev = NULL;
    else c->tail = NULL;
    victim->prev = victim->next = NULL;
    if (c->count) c->count--;
    c->evictions++;
    return victim;
}
