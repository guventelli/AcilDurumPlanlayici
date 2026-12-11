#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#include "../include/graph.h"
#include "../include/avl.h"
#include "../include/trie.h"
#include "../include/structures.h"
#include "../include/sort_search.h"
#include "../include/benchmark.h"

#define MAX_AMBULANCES 20

typedef struct Ambulance {
    char plate[20];
    int current_node;
    bool is_available;
} Ambulance;

Graph* city_graph = NULL;
AVLNode* hospital_tree = NULL;
TrieNode* search_trie = NULL;
MinHeap emergency_queue;
Queue completed_queue;
Stack undo_stack;

Ambulance ambulances[MAX_AMBULANCES];
int ambulance_count = 0;

EmergencyCall completed_logs[MAX_ITEMS];
int completed_count = 0;
int next_call_id = 1001;

// Geçerli kavşak kontrolü (Segmentation Fault koruması)
bool is_valid_node(int id) {
    return (id >= 0 && id < MAX_NODES && city_graph->nodes[id].id != -1);
}

void load_map_csv(const char* filename) {
    FILE* file = fopen(filename, "r");
    if (!file) { printf("HATA: %s acilamadi!\n", filename); return; }
    char line[256];
    while (fgets(line, sizeof(line), file)) {
        line[strcspn(line, "\r\n")] = 0;
        if (strlen(line) == 0 || line[0] == '#') continue;
        char* token = strtok(line, ",");
        if (strcmp(token, "NODE") == 0) {
            int id = atoi(strtok(NULL, ","));
            char* name = strtok(NULL, ",");
            add_node(city_graph, id, name);
            trie_insert(search_trie, name, id);
        } else if (strcmp(token, "EDGE") == 0) {
            int u = atoi(strtok(NULL, ","));
            int v = atoi(strtok(NULL, ","));
            double time = atof(strtok(NULL, ","));
            double traffic = atof(strtok(NULL, ","));
            add_edge(city_graph, u, v, time, traffic);
        }
    }
    fclose(file);
}

void load_hospitals_csv(const char* filename) {
    FILE* file = fopen(filename, "r");
    if (!file) { printf("HATA: %s acilamadi!\n", filename); return; }
    char line[256];
    while (fgets(line, sizeof(line), file)) {
        line[strcspn(line, "\r\n")] = 0;
        if (strlen(line) == 0) continue;
        Hospital h;
        h.id = atoi(strtok(line, ","));
        strcpy(h.name, strtok(NULL, ","));
        h.node_id = atoi(strtok(NULL, ","));
        h.available_beds = atoi(strtok(NULL, ","));
        hospital_tree = avl_insert(hospital_tree, h);
        trie_insert(search_trie, h.name, h.id);
    }
    fclose(file);
}

void load_ambulances_csv(const char* filename) {
    FILE* file = fopen(filename, "r");
    if (!file) { printf("HATA: %s acilamadi!\n", filename); return; }
    char line[256];
    while (fgets(line, sizeof(line), file)) {
        line[strcspn(line, "\r\n")] = 0;
        if (strlen(line) == 0) continue;
        strcpy(ambulances[ambulance_count].plate, strtok(line, ","));
        ambulances[ambulance_count].current_node = atoi(strtok(NULL, ","));
        ambulances[ambulance_count].is_available = (atoi(strtok(NULL, ",")) == 1);
        ambulance_count++;
    }
    fclose(file);
}

int load_calls_csv(const char* filename) {
    FILE* file = fopen(filename, "r");
    if (!file) { printf("HATA: %s acilamadi!\n", filename); return 0; }
    char line[256];
    int loaded = 0;
    while (fgets(line, sizeof(line), file)) {
        line[strcspn(line, "\r\n")] = 0;
        if (strlen(line) == 0 || line[0] == '#') continue;
        EmergencyCall c;
        c.call_id = next_call_id++;
        c.node_id = atoi(strtok(line, ","));
        c.priority = atoi(strtok(NULL, ","));
        strcpy(c.description, strtok(NULL, ","));
        c.response_time = 0.0;
        if (is_valid_node(c.node_id) && c.priority >= 1 && c.priority <= 3) {
            heap_push(&emergency_queue, c);
            loaded++;
        }
    }
    fclose(file);
    return loaded;
}

void find_nearest_hospital_helper(AVLNode* root, int incident_node, double* min_time, Hospital* best_hosp, RouteResult* best_route) {
    if (!root) return;
    find_nearest_hospital_helper(root->left, incident_node, min_time, best_hosp, best_route);
    if (root->data.available_beds > 0) {
        RouteResult r = dijkstra_shortest_time(city_graph, incident_node, root->data.node_id);
        if (r.reachable && r.total_time < *min_time) {
            *min_time = r.total_time;
            *best_hosp = root->data;
            *best_route = r;
        }
    }
    find_nearest_hospital_helper(root->right, incident_node, min_time, best_hosp, best_route);
}

bool dispatch_next_emergency() {
    if (heap_is_empty(&emergency_queue)) {
        printf("\n[BILGI] Bekleyen acil durum ihbari yok.\n");
        return false;
    }

    EmergencyCall call = heap_pop(&emergency_queue);
    printf("\n==================================================\n");
    printf("ACIL SEVK -> IHB. ID: #%d | Oncelik: %d | Olay Yeri: [%d] %s (%s)\n",
           call.call_id, call.priority, call.node_id, city_graph->nodes[call.node_id].name, call.description);
    printf("==================================================\n");

    int best_amb_idx = -1;
    double min_amb_time = INF;
    RouteResult amb_to_scene_route;

    for (int i = 0; i < ambulance_count; i++) {
        if (ambulances[i].is_available) {
            RouteResult r = dijkstra_shortest_time(city_graph, ambulances[i].current_node, call.node_id);
            if (r.reachable && r.total_time < min_amb_time) {
                min_amb_time = r.total_time;
                best_amb_idx = i;
                amb_to_scene_route = r;
            }
        }
    }

    if (best_amb_idx == -1) {
        printf("[KRITIK UYARI] Olay yerine ulasabilecek musait ambulans yok! Ihbar kuyruga geri alindi.\n");
        heap_push(&emergency_queue, call);
        return false;
    }

    double min_hosp_time = INF;
    Hospital target_hosp = {-1, "", -1, 0};
    RouteResult scene_to_hosp_route;

    find_nearest_hospital_helper(hospital_tree, call.node_id, &min_hosp_time, &target_hosp, &scene_to_hosp_route);

    if (target_hosp.id == -1) {
        printf("[KRITIK UYARI] Hicbir hastanede bos yatak kalmadi!\n");
        return false;
    }

    printf("[1] Ambulans : %s (%s) -> %.1f dk | Rota: ",
           ambulances[best_amb_idx].plate, city_graph->nodes[ambulances[best_amb_idx].current_node].name, min_amb_time);
    for (int i = 0; i < amb_to_scene_route.path_length; i++) {
        printf("%s%s", city_graph->nodes[amb_to_scene_route.path[i]].name,
               (i < amb_to_scene_route.path_length - 1) ? " -> " : "\n");
    }

    printf("[2] Hastane  : %s (Bos Yatak: %d -> %d) -> %.1f dk | Rota: ",
           target_hosp.name, target_hosp.available_beds, target_hosp.available_beds - 1, min_hosp_time);
    for (int i = 0; i < scene_to_hosp_route.path_length; i++) {
        printf("%s%s", city_graph->nodes[scene_to_hosp_route.path[i]].name,
               (i < scene_to_hosp_route.path_length - 1) ? " -> " : "\n");
    }

    double total_mission_time = min_amb_time + min_hosp_time;
    printf("[3] TOPLAM MUDAHALE SURESI: %.1f dakika\n", total_mission_time);

    ambulances[best_amb_idx].current_node = target_hosp.node_id;
    AVLNode* h_node = avl_search(hospital_tree, target_hosp.id);
    if (h_node) h_node->data.available_beds--;

    call.response_time = total_mission_time;
    queue_enqueue(&completed_queue, call);
    if (completed_count < MAX_ITEMS) completed_logs[completed_count++] = call;
    return true;
}

void export_report_csv(const char* filename) {
    FILE* file = fopen(filename, "w");
    if (!file) { printf("Rapor dosyasi olusturulamadi!\n"); return; }
    fprintf(file, "Ihbar_ID,Bolge_ID,Oncelik,Aciklama,Toplam_Mudahale_Suresi_Dk\n");
    for (int i = 0; i < completed_count; i++) {
        fprintf(file, "%d,%d,%d,%s,%.1f\n",
                completed_logs[i].call_id, completed_logs[i].node_id,
                completed_logs[i].priority, completed_logs[i].description, completed_logs[i].response_time);
    }
    fclose(file);
    printf("[BASARILI] Rapor '%s' dosyasina kaydedildi.\n", filename);
}

int main() {
    city_graph = create_graph();
    search_trie = trie_create_node();
    heap_init(&emergency_queue);
    queue_init(&completed_queue);
    stack_init(&undo_stack);

    load_map_csv("data/harita.csv");
    load_hospitals_csv("data/hastaneler.csv");
    load_ambulances_csv("data/ambulanslar.csv");

    int choice;
    while (1) {
        printf("\n================ 112 ACIL DURUM YONETIM SISTEMI ================\n");
        printf("1. Sehir Haritasini ve Yol Durumunu Goruntule (Graf)\n");
        printf("2. Hastaneleri ve Yatak Kapasitelerini Listele (AVL Tree)\n");
        printf("3. Konum / Hastane Ismi Ara (Trie Autocomplete)\n");
        printf("4. Yeni 112 Acil Ihbari Gir (Manuel - Min-Heap)\n");
        printf("5. Toplu Ihbar Dosyasini Yukle ve Simule Et (ihbarlar.csv)\n");
        printf("6. Siradaki En Kritik Ihbara Ambulans Sevk Et (Min-Heap Dijkstra)\n");
        printf("7. En Az Kavsakli Alternatif Rota Hesapla (BFS)\n");
        printf("8. Yol Kapat / Trafige Ac (Dinamik Graf + Stack Kaydi)\n");
        printf("9. Son Yol Islemini Geri Al (Stack - UNDO)\n");
        printf("10. Tamamlanan Mudahaleleri Sirala ve Ara (QuickSort/MergeSort/BinarySearch)\n");
        printf("11. Birim Testleri ve Performans Olcumlerini Calistir (Benchmark)\n");
        printf("12. Gun Sonu Raporunu Disa Aktar (CSV) ve Cikis\n");
        printf("Seciminiz: ");
        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n');
            printf("[HATA] Lutfen gecerli bir sayi girin!\n");
            continue;
        }

        if (choice == 1) {
            print_graph(city_graph);
        } else if (choice == 2) {
            printf("\n=== HASTANELER (AVL AGACI SIRALI) ===\n");
            avl_print_inorder(hospital_tree);
        } else if (choice == 3) {
            char prefix[64];
            printf("Aranacak kelime baslangici (orn: kad, mal, goz): ");
            scanf("%63s", prefix);
            trie_autocomplete(search_trie, prefix);
        } else if (choice == 4) {
            EmergencyCall c;
            c.call_id = next_call_id++;
            printf("Olay Yeri Kavsak ID (0-9): ");
            scanf("%d", &c.node_id);
            if (!is_valid_node(c.node_id)) {
                printf("[HATA] Gecersiz Kavsak ID! 0 ile 9 arasinda bir deger girin.\n");
                continue;
            }
            printf("Aciliyet Onceligi (1: Kritik, 2: Orta, 3: Hafif): ");
            scanf("%d", &c.priority);
            if (c.priority < 1 || c.priority > 3) {
                printf("[HATA] Oncelik 1, 2 veya 3 olmalidir!\n");
                continue;
            }
            printf("Vaka Aciklamasi (bosluksuz, orn: Trafik_Kazasi): ");
            scanf("%63s", c.description);
            c.response_time = 0.0;
            heap_push(&emergency_queue, c);
            printf("[EKLENDI] Ihbar #%d oncelik kuyruguna alindi.\n", c.call_id);
        } else if (choice == 5) {
            int count = load_calls_csv("data/ihbarlar.csv");
            printf("[YUKLENDI] data/ihbarlar.csv dosyasindan %d adet vaka Min-Heap kuyruguna alindi.\n", count);
            printf("Tum vakalar oncelik sirasina gore otomatik sevk ediliyor...\n");
            while (!heap_is_empty(&emergency_queue)) {
                if (!dispatch_next_emergency()) break;
            }
        } else if (choice == 6) {
            dispatch_next_emergency();
        } else if (choice == 7) {
            int s, e;
            printf("Baslangic Kavsak ID ve Hedef Kavsak ID girin: ");
            scanf("%d %d", &s, &e);
            if (!is_valid_node(s) || !is_valid_node(e)) {
                printf("[HATA] Gecersiz baslangic veya hedef kavsak ID!\n");
                continue;
            }
            RouteResult bfs_res = bfs_min_hops(city_graph, s, e);
            if (bfs_res.reachable) {
                printf("BFS En Az Durakli Rota (%d durak): ", bfs_res.path_length);
                for (int i = 0; i < bfs_res.path_length; i++) {
                    printf("%s%s", city_graph->nodes[bfs_res.path[i]].name,
                           (i < bfs_res.path_length - 1) ? " -> " : "\n");
                }
            } else {
                printf("Ulasim yolu bulunamadi!\n");
            }
        } else if (choice == 8) {
            int u, v, status;
            printf("Kapatilacak/Acilacak Yolun Iki Kavsak ID'si (orn: 0 1): ");
            scanf("%d %d", &u, &v);
            if (!is_valid_node(u) || !is_valid_node(v)) {
                printf("[HATA] Gecersiz kavsak ID!\n");
                continue;
            }
            printf("Durum (0: Kapat, 1: Ac): ");
            scanf("%d", &status);
            if (set_edge_status(city_graph, u, v, status == 1)) {
                UndoAction act = {u, v, !(status == 1)};
                stack_push(&undo_stack, act);
                printf("[GUNCELLENDI] %s <-> %s yolu %s durumuna getirildi.\n",
                       city_graph->nodes[u].name, city_graph->nodes[v].name, status ? "ACIK" : "KAPALI");
            } else {
                printf("[UYARI] Belirtilen kavsaklar arasinda dogrudan yol yok.\n");
            }
        } else if (choice == 9) {
            if (stack_is_empty(&undo_stack)) {
                printf("[BILGI] Geri alinacak bir yol islemi yok.\n");
            } else {
                UndoAction last = stack_pop(&undo_stack);
                set_edge_status(city_graph, last.src_node, last.dest_node, last.prev_status);
                printf("[UNDO BASARILI] %s <-> %s yolu eski haline (%s) donduruldu.\n",
                       city_graph->nodes[last.src_node].name,
                       city_graph->nodes[last.dest_node].name,
                       last.prev_status ? "ACIK" : "KAPALI");
            }
        } else if (choice == 10) {
            if (completed_count == 0) {
                printf("[BILGI] Henuz tamamlanmis mudahale yok.\n");
                continue;
            }
            int sort_choice;
            printf("1: Sureye Gore Sirala (QuickSort) + Binary Search\n2: Oncelige Gore Sirala (MergeSort)\nSecim: ");
            scanf("%d", &sort_choice);
            if (sort_choice == 1) {
                quick_sort_calls(completed_logs, 0, completed_count - 1);
                printf("\n--- MUDAHALE SURESINE GORE SIRALI (QUICKSORT) ---\n");
                for (int i = 0; i < completed_count; i++) {
                    printf("#%d | Oncelik: %d | %s | Sure: %.1f dk\n",
                           completed_logs[i].call_id, completed_logs[i].priority,
                           completed_logs[i].description, completed_logs[i].response_time);
                }
                double target;
                printf("Binary Search ile aranacak hedef sure (dk): ");
                scanf("%lf", &target);
                int idx = binary_search_by_time(completed_logs, completed_count, target);
                if (idx != -1)
                    printf("Bulundu -> Ihbar #%d (%.1f dk)\n", completed_logs[idx].call_id, completed_logs[idx].response_time);
                else
                    printf("Bu sureye yakin kayit bulunamadi.\n");
            } else {
                merge_sort_calls(completed_logs, 0, completed_count - 1);
                printf("\n--- ONCELIGE GORE SIRALI (MERGESORT) ---\n");
                for (int i = 0; i < completed_count; i++) {
                    printf("Oncelik: %d | #%d | %s | Sure: %.1f dk\n",
                           completed_logs[i].priority, completed_logs[i].call_id,
                           completed_logs[i].description, completed_logs[i].response_time);
                }
            }
        } else if (choice == 11) {
            run_unit_tests_and_benchmarks();
        } else if (choice == 12) {
            export_report_csv("data/gun_sonu_raporu.csv");
            break;
        } else {
            printf("[HATA] Gecersiz menu secimi!\n");
        }
    }

    free_graph(city_graph);
    avl_free(hospital_tree);
    trie_free(search_trie);
    return 0;
}