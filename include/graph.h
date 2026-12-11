#ifndef GRAPH_H
#define GRAPH_H

#include <stdbool.h>

#define MAX_NODES 50
#define MAX_NAME_LEN 64
#define INF 999999.0

// Komşuluk listesi kenar yapısı
typedef struct Edge {
    int dest;
    double base_time;       // Dakika cinsinden normal süre
    double traffic_factor;  // Trafik yoğunluk çarpanı (örn: 1.0 - 2.0)
    bool is_open;           // Yol açık mı? (Dinamik yol kapatma için)
    struct Edge* next;
} Edge;

// Düğüm (Kavşak / Bölge) yapısı
typedef struct Node {
    int id;
    char name[MAX_NAME_LEN];
    Edge* head;
} Node;

// Graf yapısı
typedef struct Graph {
    int num_nodes;
    Node nodes[MAX_NODES];
} Graph;

// Rota sonucu yapısı
typedef struct RouteResult {
    double total_time;
    int path[MAX_NODES];
    int path_length;
    bool reachable;
} RouteResult;

// Fonksiyon prototipleri
Graph* create_graph();
void add_node(Graph* g, int id, const char* name);
void add_edge(Graph* g, int src, int dest, double base_time, double traffic_factor);
bool set_edge_status(Graph* g, int src, int dest, bool is_open);
void update_traffic(Graph* g, int src, int dest, double new_factor);
RouteResult dijkstra_shortest_time(Graph* g, int start_id, int end_id);
RouteResult bfs_min_hops(Graph* g, int start_id, int end_id);
void print_graph(Graph* g);
void free_graph(Graph* g);

#endif