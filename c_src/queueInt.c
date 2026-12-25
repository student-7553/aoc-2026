#include <stdlib.h>

// One queue item: a node index and its distance.
typedef struct {
    int index;
    int distance;
} QueueEntry;

// Growable FIFO queue of QueueEntry, implemented as a ring buffer.
typedef struct {
    QueueEntry *data;
    size_t head;     // index of the front element
    size_t size;     // number of elements currently stored
    size_t capacity; // allocated slots
} IntQueue;

void queue_init(IntQueue *q) {
    q->data = NULL;
    q->head = 0;
    q->size = 0;
    q->capacity = 0;
}

// Returns 0 on success, -1 on allocation failure.
int queue_push(IntQueue *q, int index, int distance) {
    if (q->size == q->capacity) {
        size_t newCap = q->capacity ? q->capacity * 2 : 8;
        QueueEntry *tmp = malloc(newCap * sizeof *tmp);
        if (tmp == NULL)
            return -1;

        // copy into the new buffer in order, so head becomes 0
        for (size_t i = 0; i < q->size; i++)
            tmp[i] = q->data[(q->head + i) % q->capacity];

        free(q->data);
        q->data = tmp;
        q->head = 0;
        q->capacity = newCap;
    }
    QueueEntry entry = {.index = index, .distance = distance};
    q->data[(q->head + q->size) % q->capacity] = entry;
    q->size++;
    return 0;
}

// Removes the front element and stores it in *out.
// Returns 0 on success, -1 if the queue is empty.
int queue_pop(IntQueue *q, QueueEntry *out) {
    if (q->size == 0)
        return -1;
    *out = q->data[q->head];
    q->head = (q->head + 1) % q->capacity;
    q->size--;
    return 0;
}

int queue_empty(const IntQueue *q) { return q->size == 0; }

void queue_free(IntQueue *q) {
    free(q->data);
    queue_init(q);
}
