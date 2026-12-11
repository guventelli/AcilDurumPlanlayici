#ifndef STRUCTURES_H
#define STRUCTURES_H

#include <stdbool.h>

#define MAX_ITEMS 100

// 112 Acil İhbar Yapısı
typedef struct EmergencyCall {
    int call_id;
    int node_id;
    int priority; // 1: Kritik, 2: Orta, 3: Hafif
    char description[64];
    double response_time; // Müdahale sonrası dolacak
} EmergencyCall;

// Min-Heap (Öncelikli İhbar Kuyruğu)
typedef struct MinHeap {
    EmergencyCall items[MAX_ITEMS];
    int size;
} MinHeap;

// FIFO Queue (Tamamlanan / Bekleyen Rapor Kuyruğu)
typedef struct Queue {
    EmergencyCall items[MAX_ITEMS];
    int front, rear, count;
} Queue;

// Stack (Undo - Yol Kapatma/Açma Geri Alma İşlemleri İçin)
typedef struct UndoAction {
    int src_node;
    int dest_node;
    bool prev_status;
} UndoAction;

typedef struct Stack {
    UndoAction items[MAX_ITEMS];
    int top;
} Stack;

// Min-Heap Fonksiyonları
void heap_init(MinHeap* h);
void heap_push(MinHeap* h, EmergencyCall call);
EmergencyCall heap_pop(MinHeap* h);
bool heap_is_empty(MinHeap* h);

// Queue Fonksiyonları
void queue_init(Queue* q);
void queue_enqueue(Queue* q, EmergencyCall call);
EmergencyCall queue_dequeue(Queue* q);
bool queue_is_empty(Queue* q);

// Stack Fonksiyonları
void stack_init(Stack* s);
void stack_push(Stack* s, UndoAction act);
UndoAction stack_pop(Stack* s);
bool stack_is_empty(Stack* s);

#endif