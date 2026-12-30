#include "Sorting.h"

void insertionSortByTds(Bore* arr[], int n) {
    for (int i = 1; i < n; i++) {
        Bore* key = arr[i];
        int j = i - 1;
        while (j >= 0 && (arr[j]->tds > key->tds || (arr[j]->tds == key->tds && arr[j]->id > key->id))) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

void selectionSortByAvailable(Bore* arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int best = i;
        for (int j = i + 1; j < n; j++) {
            if (arr[j]->available > arr[best]->available) {
                best = j;
            }
        }
        if (best != i) {
            Bore* temp = arr[i];
            arr[i] = arr[best];
            arr[best] = temp;
        }
    }
}
