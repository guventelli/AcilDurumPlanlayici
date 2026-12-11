#include <stdio.h>
#include "../include/structures.h"

// --- MIN-HEAP ---
void heap_init(MinHeap* h) { h->size = 0; }
bool heap_is_empty(MinHeap* h) { return h->size == 0; }

void heap_push(MinHeap* h, EmergencyCall call) {
    if (h->size >= MAX_ITEMS) return;
    int i = h->size++;
    h->items[i] = call;
    while (i != 0 && h->items[(i - 1) / 2].priority > h->items[i].priority) {
        EmergencyCall temp = h->items[i];
        h->items[i] = h->items[(i - 1) / 2];
        h->items[(i - 1) / 2] = temp;
        i = (i - 1) / 2;
    }
}

EmergencyCall heap_pop(MinHeap* h) {
    EmergencyCall empty = {-1, -1, 99, "", 0};
    if (h->size <= 0) return empty;
    if (h->size == 1) return h->items[--h->size];

    EmergencyCall root = h->items[0];
    h->items[0] = h->items[--h->size];

    int i = 0;
    while (1) {
        int smallest = i;
        int left = 2 * i + 1;
        int right = 2 * i + 2;
        if (left < h->size && h->items[left].priority < h->items[smallest].priority) smallest = left;
        if (right < h->size && h->items[right].priority < h->items[smallest].priority) smallest = right;
        if (smallest != i) {
            EmergencyCall temp = h->items[i];
            h->items[i] = h->items[smallest];
            h->items[smallest] = temp;
            i = smallest;
        } else break;
    }
    return root;
}

// --- FIFO QUEUE ---
void queue_init(Queue* q) { q->front = 0; q->rear = -1; q->count = 0; }
bool queue_is_empty(Queue* q) { return q->count == 0; }

void queue_enqueue(Queue* q, EmergencyCall call) {
    if (q->count >= MAX_ITEMS) return;
    q->rear = (q->rear + 1) % MAX_ITEMS;
    q->items[q->rear] = call;
    q->count++;
}

EmergencyCall queue_dequeue(Queue* q) {
    EmergencyCall empty = {-1, -1, 99, "", 0};
    if (q->count <= 0) return empty;
    EmergencyCall item = q->items[q->front];
    q->front = (q->front + 1) % MAX_ITEMS;
    q->count--;
    return item;
}

// --- STACK (UNDO) ---
void stack_init(Stack* s) { s->top = -1; }
bool stack_is_empty(Stack* s) { return s->top == -1; }

void stack_push(Stack* s, UndoAction act) {
    if (s->top >= MAX_ITEMS - 1) return;
    s->items[++(s->top)] = act;
}

UndoAction stack_pop(Stack* s) {
    UndoAction empty = {-1, -1, true};
    if (s->top < 0) return empty;
    return s->items[(s->top)--];
}