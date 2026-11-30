#pragma once
#include "DynamicArray.h"


template <typename T, typename Less>
void mergeSortRec(DynamicArray<T>& a, DynamicArray<T>& tmp, int l, int r, Less less) {
    if (l >= r) return;                        
    int m = (l + r) / 2;
    mergeSortRec(a, tmp, l, m, less);
    mergeSortRec(a, tmp, m + 1, r, less);
    int i = l, j = m + 1, k = l;
    while (i <= m && j <= r) {
        if (less(a[j], a[i])) tmp[k++] = a[j++];
        else                  tmp[k++] = a[i++];
    }
    while (i <= m) tmp[k++] = a[i++];
    while (j <= r) tmp[k++] = a[j++];
    for (k = l; k <= r; ++k) a[k] = tmp[k];
}

template <typename T, typename Less>
void mergeSort(DynamicArray<T>& a, Less less) {
    if (a.size() < 2) return;
    DynamicArray<T> tmp = a;
    mergeSortRec(a, tmp, 0, a.size() - 1, less);
}

template <typename T, typename Less>
void insertionSort(DynamicArray<T>& a, Less less) {
    for (int i = 1; i < a.size(); ++i) {
        T key = a[i];
        int j = i - 1;
        while (j >= 0 && less(key, a[j])) { a[j + 1] = a[j]; --j; }
        a[j + 1] = key;
    }
}
