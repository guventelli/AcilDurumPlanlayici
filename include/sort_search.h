#ifndef SORT_SEARCH_H
#define SORT_SEARCH_H

#include "structures.h"

void quick_sort_calls(EmergencyCall arr[], int low, int high);
void merge_sort_calls(EmergencyCall arr[], int left, int right);
int binary_search_by_time(EmergencyCall arr[], int n, double target_time);

#endif