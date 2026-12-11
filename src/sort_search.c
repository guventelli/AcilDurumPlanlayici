#include "../include/sort_search.h"

// QuickSort (Müdahale süresine göre artan sıralama)
static int partition(EmergencyCall arr[], int low, int high) {
    double pivot = arr[high].response_time;
    int i = low - 1;
    for (int j = low; j < high; j++) {
        if (arr[j].response_time <= pivot) {
            i++;
            EmergencyCall temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
        }
    }
    EmergencyCall temp = arr[i + 1];
    arr[i + 1] = arr[high];
    arr[high] = temp;
    return i + 1;
}

void quick_sort_calls(EmergencyCall arr[], int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quick_sort_calls(arr, low, pi - 1);
        quick_sort_calls(arr, pi + 1, high);
    }
}

// MergeSort (Öncelik derecesine göre sıralama)
static void merge(EmergencyCall arr[], int l, int m, int r) {
    int n1 = m - l + 1;
    int n2 = r - m;
    EmergencyCall L[MAX_ITEMS], R[MAX_ITEMS];

    for (int i = 0; i < n1; i++) L[i] = arr[l + i];
    for (int j = 0; j < n2; j++) R[j] = arr[m + 1 + j];

    int i = 0, j = 0, k = l;
    while (i < n1 && j < n2) {
        if (L[i].priority <= R[j].priority) arr[k++] = L[i++];
        else arr[k++] = R[j++];
    }
    while (i < n1) arr[k++] = L[i++];
    while (j < n2) arr[k++] = R[j++];
}

void merge_sort_calls(EmergencyCall arr[], int l, int r) {
    if (l < r) {
        int m = l + (r - l) / 2;
        merge_sort_calls(arr, l, m);
        merge_sort_calls(arr, m + 1, r);
        merge(arr, l, m, r);
    }
}

// Binary Search (Sıralanmış dizide belirli müdahale süresini arama)
int binary_search_by_time(EmergencyCall arr[], int n, double target_time) {
    int left = 0, right = n - 1;
    while (left <= right) {
        int mid = left + (right - left) / 2;
        if (arr[mid].response_time >= target_time - 0.5 && arr[mid].response_time <= target_time + 0.5)
            return mid;
        if (arr[mid].response_time < target_time) left = mid + 1;
        else right = mid - 1;
    }
    return -1;
}