#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/graph.h"

// Dijkstra için özel Min-Heap Düğümü
typedef struct DijkstraNode {
    int vertex;
    double dist;
} DijkstraNode;

typedef struct DijkstraHeap {
    DijkstraNode items[MAX_NODES * MAX_NODES];
    int size;
} DijkstraHeap;

static void dheap_push(DijkstraHeap* h, int v, double d) {
    int i = h->size++;
    h->items[i].vertex = v;
    h->items[i].dist = d;
    while (i > 0 && h->items[(i - 1) / 2].dist > h->items[i].dist) {
        DijkstraNode tmp = h->items[i];
        h->items[i] = h->items[(i - 1) / 2];
        h->items[(i - 1) / 2] = tmp;
        i = (i - 1) / 2;
    }
}

static DijkstraNode dheap_pop(DijkstraHeap* h) {
    DijkstraNode root = h->items[0];
    h->items[0] = h->items[--h->size];
    int i = 0;
    while (1) {
        int smallest = i;
        int l = 2 * i + 1, r = 2 * i + 2;
        if (l < h->size && h->items[l].dist < h->items[smallest].dist) smallest = l;
        if (r < h->size && h->items[r].dist < h->items[smallest].dist) smallest = r;
        if (smallest != i) {
            DijkstraNode tmp = h->items[i];
            h->items[i] = h->items[smallest];
            h->items[smallest] = tmp;
            i = smallest;
        } else break;
    }
    return root;
}

Graph* create_graph() {
    Graph* g = (Graph*)malloc(sizeof(Graph));
    if (!g) return NULL;
    g->num_nodes = 0;
    for (int i = 0; i < MAX_NODES; i++) {
        g->nodes[i].id = -1;
        g->nodes[i].name[0] = '\0';
        g->nodes[i].head = NULL;
    }
    return g;
}

void add_node(Graph* g, int id, const char* name) {
    if (!g || id < 0 || id >= MAX_NODES) return;
    if (g->nodes[id].id == -1) g->num_nodes++;
    g->nodes[id].id = id;
    strncpy(g->nodes[id].name, name, MAX_NAME_LEN - 1);
    g->nodes[id].name[MAX_NAME_LEN - 1] = '\0';
}

static void add_directed_edge(Graph* g, int src, int dest, double base_time, double traffic_factor) {
    Edge* new_edge = (Edge*)malloc(sizeof(Edge));
    new_edge->dest = dest;
    new_edge->base_time = base_time;
    new_edge->traffic_factor = traffic_factor;
    new_edge->is_open = true;
    new_edge->next = g->nodes[src].head;
    g->nodes[src].head = new_edge;
}

void add_edge(Graph* g, int src, int dest, double base_time, double traffic_factor) {
    if (!g || src < 0 || src >= MAX_NODES || dest < 0 || dest >= MAX_NODES) return;
    add_directed_edge(g, src, dest, base_time, traffic_factor);
    add_directed_edge(g, dest, src, base_time, traffic_factor);
}

bool set_edge_status(Graph* g, int src, int dest, bool is_open) {
    if (!g || src < 0 || src >= MAX_NODES || dest < 0 || dest >= MAX_NODES) return false;
    bool updated = false;
    for (Edge* curr = g->nodes[src].head; curr; curr = curr->next) {
        if (curr->dest == dest) { curr->is_open = is_open; updated = true; }
    }
    for (Edge* curr = g->nodes[dest].head; curr; curr = curr->next) {
        if (curr->dest == src) { curr->is_open = is_open; updated = true; }
    }
    return updated;
}

void update_traffic(Graph* g, int src, int dest, double new_factor) {
    if (!g || src < 0 || src >= MAX_NODES || dest < 0 || dest >= MAX_NODES) return;
    for (Edge* curr = g->nodes[src].head; curr; curr = curr->next) {
        if (curr->dest == dest) curr->traffic_factor = new_factor;
    }
    for (Edge* curr = g->nodes[dest].head; curr; curr = curr->next) {
        if (curr->dest == src) curr->traffic_factor = new_factor;
    }
}

// Min-Heap Optimize Edilmiş Dijkstra: O((V + E) log V)
RouteResult dijkstra_shortest_time(Graph* g, int start_id, int end_id) {
    RouteResult res = {INF, {0}, 0, false};
    if (!g || start_id < 0 || start_id >= MAX_NODES || end_id < 0 || end_id >= MAX_NODES) return res;
    if (g->nodes[start_id].id == -1 || g->nodes[end_id].id == -1) return res;

    double dist[MAX_NODES];
    int parent[MAX_NODES];
    bool visited[MAX_NODES] = {false};

    for (int i = 0; i < MAX_NODES; i++) {
        dist[i] = INF;
        parent[i] = -1;
    }

    DijkstraHeap pq;
    pq.size = 0;
    dist[start_id] = 0.0;
    dheap_push(&pq, start_id, 0.0);

    while (pq.size > 0) {
        DijkstraNode top = dheap_pop(&pq);
        int u = top.vertex;

        if (visited[u]) continue;
        visited[u] = true;
        if (u == end_id) break;

        for (Edge* edge = g->nodes[u].head; edge; edge = edge->next) {
            if (edge->is_open && !visited[edge->dest]) {
                double weight = edge->base_time * edge->traffic_factor;
                if (dist[u] + weight < dist[edge->dest]) {
                    dist[edge->dest] = dist[u] + weight;
                    parent[edge->dest] = u;
                    dheap_push(&pq, edge->dest, dist[edge->dest]);
                }
            }
        }
    }

    if (dist[end_id] < INF) {
        res.reachable = true;
        res.total_time = dist[end_id];
        int temp_path[MAX_NODES], idx = 0;
        for (int v = end_id; v != -1; v = parent[v]) temp_path[idx++] = v;
        res.path_length = idx;
        for (int i = 0; i < idx; i++) res.path[i] = temp_path[idx - 1 - i];
    }
    return res;
}

RouteResult bfs_min_hops(Graph* g, int start_id, int end_id) {
    RouteResult res = {0, {0}, 0, false};
    if (!g || start_id < 0 || start_id >= MAX_NODES || end_id < 0 || end_id >= MAX_NODES) return res;
    if (g->nodes[start_id].id == -1 || g->nodes[end_id].id == -1) return res;

    bool visited[MAX_NODES] = {false};
    int parent[MAX_NODES];
    int queue[MAX_NODES], front = 0, rear = 0;

    for (int i = 0; i < MAX_NODES; i++) parent[i] = -1;

    visited[start_id] = true;
    queue[rear++] = start_id;

    while (front < rear) {
        int u = queue[front++];
        if (u == end_id) { res.reachable = true; break; }

        for (Edge* edge = g->nodes[u].head; edge; edge = edge->next) {
            if (edge->is_open && !visited[edge->dest]) {
                visited[edge->dest] = true;
                parent[edge->dest] = u;
                queue[rear++] = edge->dest;
            }
        }
    }

    if (res.reachable) {
        int temp_path[MAX_NODES], idx = 0;
        for (int v = end_id; v != -1; v = parent[v]) temp_path[idx++] = v;
        res.path_length = idx;
        for (int i = 0; i < idx; i++) res.path[i] = temp_path[idx - 1 - i];
    }
    return res;
}

void print_graph(Graph* g) {
    printf("\n=== SEHIR ULASIM AGI ===\n");
    for (int i = 0; i < MAX_NODES; i++) {
        if (g->nodes[i].id != -1) {
            printf("[%d] %-18s -> ", g->nodes[i].id, g->nodes[i].name);
            for (Edge* e = g->nodes[i].head; e; e = e->next) {
                printf("%s (%.1f dk, %.1fx, %s) | ",
                       g->nodes[e->dest].name, e->base_time, e->traffic_factor,
                       e->is_open ? "ACIK" : "KAPALI");
            }
            printf("\n");
        }
    }
}

void free_graph(Graph* g) {
    if (!g) return;
    for (int i = 0; i < MAX_NODES; i++) {
        Edge* curr = g->nodes[i].head;
        while (curr) {
            Edge* tmp = curr;
            curr = curr->next;
            free(tmp);
        }
    }
    free(g);
}