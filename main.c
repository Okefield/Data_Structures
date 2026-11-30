//Testprogramm für linkedlist und doublelikedlist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "linkedlist.h"
#include "doubleLinkedList.h"

#define BENCHMARK_N 30000

void print_ll(node_t *head) {
    if (head == NULL) {
        printf("[leer]\n");
        return;
    }

    uint32_t len = ll_getLength(head);
    double *arr = (double *)malloc(len * sizeof(double));
    if (arr == NULL) {
        return;
    }

    if (ll_to_array(head, arr) == 0) {
        printf("[");
        for (uint32_t i = 0; i < len; i++) {
            printf("%.2f", arr[i]);
            if (i < len - 1) {
                printf(", ");
            }
        }
        printf("]\n");
    }

    free(arr);
}

void print_dll(DoubleLinkedList *list, int count) {
    if (list == NULL || count <= 0) {
        printf("[leer]\n");
        return;
    }

    double *arr = (double *)malloc((size_t)count * sizeof(double));
    if (arr == NULL) {
        return;
    }

    if (dll_toarray(list, arr) == 1) {
        printf("[");
        for (int i = 0; i < count; i++) {
            printf("%.2f", arr[i]);
            if (i < count - 1) {
                printf(", ");
            }
        }
        printf("]\n");
    }

    free(arr);
}

int main(void) {
    printf("TEIL 1: VALIDIERUNG (FUNKTIONSTEST)\n");
    printf("==================================================\n\n");

    printf("--- 1.1 LinkedList ---\n");
    node_t *ll = NULL;
    double val = 0.0;

    printf("Startzustand: ");
    print_ll(ll);

    printf("ll_push(10.50) und ll_push(20.25) am Anfang einfuegen:\n");
    ll_push(&ll, 10.50);
    ll_push(&ll, 20.25);
    print_ll(ll);

    printf("ll_push_back(30.75) und ll_push_back(40.00) am Ende einfuegen:\n");
    ll_push_back(&ll, 30.75);
    ll_push_back(&ll, 40.00);
    print_ll(ll);

    printf("ll_add(99.99, Position 2) in der Mitte einfuegen:\n");
    ll_add(&ll, 99.99, 2);
    print_ll(ll);

    printf("ll_getLength(): %u Elemente\n", ll_getLength(ll));

    printf("ll_find(99.99): Index = %d\n", ll_find(ll, 99.99));
    printf("ll_find(123.45): Index = %d\n", ll_find(ll, 123.45));

    printf("ll_rm(Position 2) gezielt loeschen:\n");
    ll_rm(&ll, 2);
    print_ll(ll);

    printf("ll_pop() Element am Anfang entfernen:\n");
    if (ll_pop(&ll, &val) == 0) {
        printf("Entferntes Element: %.2f -> Liste: ", val);
    }
    print_ll(ll);

    printf("ll_pop_back() Element am Ende entfernen:\n");
    if (ll_pop_back(&ll, &val) == 0) {
        printf("Entferntes Element: %.2f -> Liste: ", val);
    }
    print_ll(ll);

    printf("ll_clear() gesamte Liste leeren:\n");
    ll_clear(&ll);
    print_ll(ll);

    printf("\n--- 1.2 DoubleLinkedList (Doppelt verkettete Liste) ---\n");
    DoubleLinkedList *dll = createDoubleLinkedList();
    int dll_count = 0;

    printf("Startzustand: ");
    print_dll(dll, dll_count);

    printf("dll_push(10.50) und dll_push(20.25) am Anfang einfuegen:\n");
    if (dll_push(dll, 10.50) == 0) dll_count++;
    if (dll_push(dll, 20.25) == 0) dll_count++;
    print_dll(dll, dll_count);

    printf("dll_push_back(30.75) und dll_push_back(40.00) am Ende einfuegen:\n");
    if (dll_push_back(dll, 30.75) == 0) dll_count++;
    if (dll_push_back(dll, 40.00) == 0) dll_count++;
    print_dll(dll, dll_count);

    printf("dll_add(99.99, Position 2) in der Mitte einfuegen:\n");
    if (dll_add(dll, 99.99, 2) == 0) dll_count++;
    print_dll(dll, dll_count);

    printf("dll_find(99.99): Index = %d\n", dll_find(dll, 99.99));
    printf("dll_find(123.45): Index = %d\n", dll_find(dll, 123.45));

    printf("dll_remove(Position 2) gezielt loeschen:\n");
    if (dll_remove(dll, 2) == 0) dll_count--;
    print_dll(dll, dll_count);

    printf("dll_pop() Element am Anfang entfernen:\n");
    if (dll_pop(dll, &val) == 0) {
        dll_count--;
        printf("Entferntes Element: %.2f -> Liste: ", val);
    }
    print_dll(dll, dll_count);

    printf("dll_pop_back() Element am Ende entfernen:\n");
    if (dll_pop_back(dll, &val) == 0) {
        dll_count--;
        printf("Entferntes Element: %.2f -> Liste: ", val);
    }
    print_dll(dll, dll_count);

    printf("dll_clear() gesamte Liste leeren:\n");
    dll_clear(dll);
    dll_count = 0;
    print_dll(dll, dll_count);
    free(dll);

    printf("TEIL 2: PERFORMANCE-BENCHMARK (N = %d)\n", BENCHMARK_N);
    printf("==================================================\n\n");

    clock_t start, end;
    double time_ll, time_dll;
    volatile int32_t search_sink = 0;

    printf(" %d Elemente am Anfang einfuegen (push)...\n", BENCHMARK_N);
    ll = NULL;
    start = clock();
    for (int i = 0; i < BENCHMARK_N; i++) {
        ll_push(&ll, (double)i);
    }
    end = clock();
    time_ll = (double)(end - start) / CLOCKS_PER_SEC;
    ll_clear(&ll);

    dll = createDoubleLinkedList();
    start = clock();
    for (int i = 0; i < BENCHMARK_N; i++) {
        dll_push(dll, (double)i);
    }
    end = clock();
    time_dll = (double)(end - start) / CLOCKS_PER_SEC;
    dll_clear(dll);
    free(dll);
    printf("  LinkedList:       %.4f Sekunden\n", time_ll);
    printf("  DoubleLinkedList: %.4f Sekunden\n\n", time_dll);

    printf("Szenario 2: %d Elemente am Ende einfuegen (push_back)...\n", BENCHMARK_N);
    ll = NULL;
    start = clock();
    for (int i = 0; i < BENCHMARK_N; i++) {
        ll_push_back(&ll, (double)i);
    }
    end = clock();
    time_ll = (double)(end - start) / CLOCKS_PER_SEC;

    dll = createDoubleLinkedList();
    start = clock();
    for (int i = 0; i < BENCHMARK_N; i++) {
        dll_push_back(dll, (double)i);
    }
    end = clock();
    time_dll = (double)(end - start) / CLOCKS_PER_SEC;
    printf("  LinkedList:       %.4f Sekunden\n", time_ll);
    printf("  DoubleLinkedList: %.4f Sekunden\n\n", time_dll);

    printf("Szenario 3: %d-mal ein Element in der Mitte suchen (find)...\n", BENCHMARK_N);
    double target = (double)(BENCHMARK_N / 2);
    start = clock();
    for (int i = 0; i < BENCHMARK_N; i++) {
        search_sink += ll_find(ll, target);
    }
    end = clock();
    time_ll = (double)(end - start) / CLOCKS_PER_SEC;

    start = clock();
    for (int i = 0; i < BENCHMARK_N; i++) {
        search_sink += dll_find(dll, target);
    }
    end = clock();
    time_dll = (double)(end - start) / CLOCKS_PER_SEC;
    printf("  LinkedList:       %.4f Sekunden\n", time_ll);
    printf("  DoubleLinkedList: %.4f Sekunden\n\n", time_dll);

    printf("Szenario 4: %d Elemente aus der Mitte loeschen (rm / remove)...\n", BENCHMARK_N);
    start = clock();
    for (int i = 0; i < BENCHMARK_N; i++) {
        int remaining = BENCHMARK_N - i;
        ll_rm(&ll, remaining / 2);
    }
    end = clock();
    time_ll = (double)(end - start) / CLOCKS_PER_SEC;

    start = clock();
    for (int i = 0; i < BENCHMARK_N; i++) {
        int remaining = BENCHMARK_N - i;
        dll_remove(dll, remaining / 2);
    }
    end = clock();
    time_dll = (double)(end - start) / CLOCKS_PER_SEC;
    ll_clear(&ll);
    dll_clear(dll);
    free(dll);
    printf("  LinkedList:       %.4f Sekunden\n", time_ll);
    printf("  DoubleLinkedList: %.4f Sekunden\n\n", time_dll);

    printf("Szenario 5: %d Elemente von hinten entfernen (pop_back)...\n", BENCHMARK_N);
    ll = NULL;
    for (int i = 0; i < BENCHMARK_N; i++) {
        ll_push(&ll, (double)i);
    }
    start = clock();
    for (int i = 0; i < BENCHMARK_N; i++) {
        ll_pop_back(&ll, &val);
    }
    end = clock();
    time_ll = (double)(end - start) / CLOCKS_PER_SEC;
    ll_clear(&ll);

    dll = createDoubleLinkedList();
    for (int i = 0; i < BENCHMARK_N; i++) {
        dll_push(dll, (double)i);
    }
    start = clock();
    for (int i = 0; i < BENCHMARK_N; i++) {
        dll_pop_back(dll, &val);
    }
    end = clock();
    time_dll = (double)(end - start) / CLOCKS_PER_SEC;
    dll_clear(dll);
    free(dll);
    printf("  LinkedList:       %.4f Sekunden\n", time_ll);
    printf("  DoubleLinkedList: %.4f Sekunden\n", time_dll);

    (void)search_sink;

    return 0;
}