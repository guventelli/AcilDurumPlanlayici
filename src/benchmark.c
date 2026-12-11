#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <assert.h>
#include "../include/benchmark.h"
#include "../include/graph.h"
#include "../include/avl.h"
#include "../include/trie.h"
#include "../include/structures.h"
#include "../include/sort_search.h"

void run_unit_tests_and_benchmarks() {
    printf("\n================ BIRIM TESTLERI VE PERFORMANS ANALIZI ================\n");
    int passed = 0, total = 5;

    // TEST 1: Min-Heap Öncelik Sırası Doğrulaması
    MinHeap h;
    heap_init(&h);
    EmergencyCall c1 = {1, 0, 3, "Hafif", 0};
    EmergencyCall c2 = {2, 1, 1, "Kritik", 0};
    EmergencyCall c3 = {3, 2, 2, "Orta", 0};
    heap_push(&h, c1);
    heap_push(&h, c2);
    heap_push(&h, c3);
    EmergencyCall popped = heap_pop(&h);
    if (popped.priority == 1 && popped.call_id == 2) {
        printf("[PASS] Test 1: Min-Heap Oncelik Kuyrugu en kritik vakayi (Oncelik 1) ilk cikardi.\n");
        passed++;
    } else {
        printf("[FAIL] Test 1: Min-Heap siralama hatasi!\n");
    }

    // TEST 2: AVL Ağacı Ekleme, Arama ve Silme Doğrulaması
    AVLNode* root = NULL;
    Hospital h1 = {201, "Test_Hosp_A", 1, 5};
    Hospital h2 = {101, "Test_Hosp_B", 2, 10};
    Hospital h3 = {301, "Test_Hosp_C", 3, 2};
    root = avl_insert(root, h1);
    root = avl_insert(root, h2);
    root = avl_insert(root, h3);
    root = avl_delete(root, 201);
    if (avl_search(root, 201) == NULL && avl_search(root, 101) != NULL) {
        printf("[PASS] Test 2: AVL Agaci dengeleme, arama ve dugum silme basarili.\n");
        passed++;
    } else {
        printf("[FAIL] Test 2: AVL Agaci hatasi!\n");
    }
    avl_free(root);

    // TEST 3: Stack (Undo) Geri Alma Doğrulaması
    Stack st;
    stack_init(&st);
    UndoAction act = {0, 1, true};
    stack_push(&st, act);
    UndoAction undone = stack_pop(&st);
    if (undone.src_node == 0 && undone.dest_node == 1 && stack_is_empty(&st)) {
        printf("[PASS] Test 3: Stack (LIFO) Undo mekanizmasi son islemi dogru geri aldi.\n");
        passed++;
    } else {
        printf("[FAIL] Test 3: Stack Undo hatasi!\n");
    }

    // TEST 4: Graf Dinamik Yol Kapatma ve Dijkstra Alternatif Rota Testi
    Graph* g = create_graph();
    add_node(g, 0, "A");
    add_node(g, 1, "B");
    add_node(g, 2, "C");
    add_edge(g, 0, 1, 5.0, 1.0);   // Kısa yol: 5 dk
    add_edge(g, 0, 2, 10.0, 1.0);  // Alternatif yol: 10 + 10 = 20 dk
    add_edge(g, 2, 1, 10.0, 1.0);
    set_edge_status(g, 0, 1, false); // Kısa yolu kapat
    RouteResult r = dijkstra_shortest_time(g, 0, 1);
    if (r.reachable && r.total_time == 20.0 && r.path_length == 3) {
        printf("[PASS] Test 4: Dijkstra kapali yolu algilayip alternatif rotaya (20.0 dk) gecti.\n");
        passed++;
    } else {
        printf("[FAIL] Test 4: Dijkstra dinamik rota hatasi!\n");
    }
    free_graph(g);

    // TEST 5: QuickSort & Binary Search Doğrulaması
    EmergencyCall arr[3] = {
        {1, 0, 1, "A", 25.0},
        {2, 0, 1, "B", 10.0},
        {3, 0, 1, "C", 18.0}
    };
    quick_sort_calls(arr, 0, 2);
    int found_idx = binary_search_by_time(arr, 3, 18.0);
    if (arr[0].response_time == 10.0 && found_idx == 1) {
        printf("[PASS] Test 5: QuickSort siralama ve Binary Search O(log n) arama basarili.\n");
        passed++;
    } else {
        printf("[FAIL] Test 5: Siralama/Arama hatasi!\n");
    }

    printf("\n--- SONUC: %d / %d Birim Testi Basariyla Gecti ---\n", passed, total);

    // PERFORMANS BENCHMARK (Zaman Ölçümü)
    printf("\n--- PERFORMANS OLCUMLERI (CPU SURESI) ---\n");
    clock_t start, end;

    // 1. 10.000 Düğümlü AVL Ağacı Ekleme & Arama Süresi
    AVLNode* perf_avl = NULL;
    start = clock();
    for (int i = 0; i < 10000; i++) {
        Hospital dummy = {i, "Perf_Hospital", i % 50, 10};
        perf_avl = avl_insert(perf_avl, dummy);
    }
    end = clock();
    double avl_insert_ms = ((double)(end - start) / CLOCKS_PER_SEC) * 1000.0;

    start = clock();
    for (int i = 0; i < 10000; i++) {
        avl_search(perf_avl, i);
    }
    end = clock();
    double avl_search_ms = ((double)(end - start) / CLOCKS_PER_SEC) * 1000.0;
    avl_free(perf_avl);

    // 2. QuickSort vs MergeSort Kıyaslaması (100 Elemanlı Dizi x 1000 Tekrar)
    EmergencyCall bench_arr1[MAX_ITEMS], bench_arr2[MAX_ITEMS];
    for (int i = 0; i < MAX_ITEMS; i++) {
        bench_arr1[i].response_time = (double)(MAX_ITEMS - i);
        bench_arr1[i].priority = (i % 3) + 1;
        bench_arr2[i] = bench_arr1[i];
    }

    start = clock();
    for (int k = 0; k < 1000; k++) quick_sort_calls(bench_arr1, 0, MAX_ITEMS - 1);
    end = clock();
    double qs_ms = ((double)(end - start) / CLOCKS_PER_SEC) * 1000.0;

    start = clock();
    for (int k = 0; k < 1000; k++) merge_sort_calls(bench_arr2, 0, MAX_ITEMS - 1);
    end = clock();
    double ms_ms = ((double)(end - start) / CLOCKS_PER_SEC) * 1000.0;

    printf("| Islem / Algoritma                     | Veri Boyutu | Gecen Sure (ms) |\n");
    printf("|---------------------------------------|-------------|-----------------|\n");
    printf("| AVL Tree Toplu Ekleme (Insert)        | 10,000      | %12.3f ms |\n", avl_insert_ms);
    printf("| AVL Tree Toplu Arama (Search)         | 10,000      | %12.3f ms |\n", avl_search_ms);
    printf("| QuickSort (1000x Iterasyon)           | 100         | %12.3f ms |\n", qs_ms);
    printf("| MergeSort (1000x Iterasyon)           | 100         | %12.3f ms |\n", ms_ms);
    printf("========================================================================\n");
}