#include "tf_cache_internal.h"
#include "util/tf_hash.h"

static void free_cached_window(tf_window_cache *wc, tf_cached_window *cw)
{
    if (!cw)
        return;
    if (cw->lru) {
        tf_lru_node *n = cw->lru;
        if (n->prev)
            n->prev->next = n->next;
        else
            wc->lru.head = n->next;
        if (n->next)
            n->next->prev = n->prev;
        else
            wc->lru.tail = n->prev;
        if (wc->lru.count)
            wc->lru.count--;
        tf_free(n);
    }
    tf_free(cw->payload_copy);
    tf_free(cw);
}

tf_window_cache *tf_window_cache_create(uint32_t capacity)
{
    tf_window_cache *wc = tf_calloc(1, sizeof(*wc));
    if (!wc) return NULL;
    tf_lru_init(&wc->lru, capacity);
    wc->slot_count = capacity ? capacity : 8;
    wc->slots = tf_calloc(wc->slot_count, sizeof(tf_cached_window *));
    if (!wc->slots) { tf_free(wc); return NULL; }
    return wc;
}

void tf_window_cache_destroy(tf_window_cache *wc)
{
    uint32_t i;
    if (!wc) return;
    for (i = 0; i < wc->slot_count; i++) {
        if (wc->slots[i]) {
            tf_free(wc->slots[i]->payload_copy);
            tf_free(wc->slots[i]->lru);
            tf_free(wc->slots[i]);
            wc->slots[i] = NULL;
        }
    }
    tf_free(wc->slots);
    memset(&wc->lru, 0, sizeof(wc->lru));
    tf_free(wc);
}

static uint32_t slot_for(uint64_t id, uint32_t n)
{
    return tf_hash_u64(id) % n;
}

int tf_window_cache_lookup(tf_window_cache *wc, uint64_t id, tf_cached_window **out)
{
    uint32_t slot;
    tf_cached_window *cw;
    if (!wc) return 0;
    slot = slot_for(id, wc->slot_count);
    cw = wc->slots[slot];
    if (cw && cw->window_id == id) {
        wc->lru.hits++;
        if (cw->lru) tf_lru_touch(&wc->lru, cw->lru);
        if (out) *out = cw;
        return 1;
    }
    wc->lru.misses++;
    return 0;
}

int tf_window_cache_insert(tf_window_cache *wc, const tf_window_record *rec,
                           const uint8_t *payload, size_t plen)
{
    uint32_t slot;
    tf_cached_window *cw;
    tf_lru_node *node;
    if (!wc || !rec) return 0;

    slot = slot_for(rec->window_id, wc->slot_count);
    if (wc->slots[slot])
        free_cached_window(wc, wc->slots[slot]);

    while (wc->lru.count >= wc->lru.capacity && wc->lru.head) {
        tf_cached_window *victim = wc->lru.head->value;
        uint32_t vs = slot_for(victim->window_id, wc->slot_count);
        if (wc->slots[vs] == victim)
            wc->slots[vs] = NULL;
        free_cached_window(wc, victim);
        wc->lru.evictions++;
    }

    cw = tf_calloc(1, sizeof(*cw));
    if (!cw) return 0;
    cw->window_id = rec->window_id;
    cw->record = *rec;
    if (plen && payload) {
        cw->payload_copy = tf_malloc(plen);
        if (!cw->payload_copy) { tf_free(cw); return 0; }
        memcpy(cw->payload_copy, payload, plen);
        cw->payload_len = plen;
    }
    node = tf_calloc(1, sizeof(*node));
    if (!node) { tf_free(cw->payload_copy); tf_free(cw); return 0; }
    node->value = cw;
    cw->lru = node;
    tf_lru_touch(&wc->lru, node);
    wc->lru.count++;
    wc->slots[slot] = cw;
    return 1;
}
