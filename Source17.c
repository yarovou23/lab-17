#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include <time.h>

int* full_array(int* ptrarr, int n);
int put_array(int* ptrarr, int n);
void copy_array(int* src, int* dst, int n);

void sort_bubble(int* ptrarr, int n);
void sort_kokteil(int* ptrarr, int n);
void sort_select(int* ptrarr, int n);
void sort_insert(int* ptrarr, int n);

void task_one();
void task_two();
void task_three();

int main() {
    setlocale(LC_ALL, "RUS");
    srand((unsigned int)time(NULL));

    task_one();
    task_two();
    task_three();

    return 0;
}

int* full_array(int* ptrarr, int n) {
    for (int i = 0; i < n; i++) {
        ptrarr[i] = rand() % 2001 - 1000;
    }
    return ptrarr;
}

int put_array(int* ptrarr, int n) {
    for (int i = 0; i < n; i++) {
        printf("%5d", ptrarr[i]);
    }
    printf("\n");
    return 0;
}

void copy_array(int* src, int* dst, int n) {
    for (int i = 0; i < n; i++) {
        dst[i] = src[i];
    }
}

void sort_bubble(int* ptrarr, int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1 - i; j++) {
            if (ptrarr[j] > ptrarr[j + 1]) {
                int temp = ptrarr[j];
                ptrarr[j] = ptrarr[j + 1];
                ptrarr[j + 1] = temp;
            }
        }
    }
}

void sort_kokteil(int* ptrarr, int n) {
    int left = 0;
    int right = n - 1;
    int swapped = 1;

    while (left < right&& swapped) {
        swapped = 0;
        for (int i = left; i < right; i++) {
            if (ptrarr[i] > ptrarr[i + 1]) {
                int temp = ptrarr[i];
                ptrarr[i] = ptrarr[i + 1];
                ptrarr[i + 1] = temp;
                swapped = 1;
            }
        }
        right--;
        for (int i = right; i > left; i--) {
            if (ptrarr[i - 1] > ptrarr[i]) {
                int temp = ptrarr[i];
                ptrarr[i] = ptrarr[i - 1];
                ptrarr[i - 1] = temp;
                swapped = 1;
            }
        }
        left++;
    }
}

void sort_select(int* ptrarr, int n) {
    for (int i = 0; i < n - 1; i++) {
        int min_idx = i;
        for (int j = i + 1; j < n; j++) {
            if (ptrarr[j] < ptrarr[min_idx]) {
                min_idx = j;
            }
        }
        if (min_idx != i) {
            int temp = ptrarr[i];
            ptrarr[i] = ptrarr[min_idx];
            ptrarr[min_idx] = temp;
        }
    }
}

void sort_insert(int* ptrarr, int n) {
    for (int i = 1; i < n; i++) {
        int temp = ptrarr[i];
        int j = i;
        while (j > 0 && ptrarr[j - 1] > temp) {
            ptrarr[j] = ptrarr[j - 1];
            j--;
        }
        ptrarr[j] = temp;
    }
}

void task_one() {
    int n = 10;
    int* base = (int*)malloc(n * sizeof(int));
    int* work = (int*)malloc(n * sizeof(int));

    if (base == NULL || work == NULL) {
        free(base);
        free(work);
        return;
    }

    full_array(base, n);

    puts("Èñõîäíûé ìàññèâ:");
    put_array(base, n);

    copy_array(base, work, n);
    sort_bubble(work, n);
    puts("Ïóçûðüêîâàÿ ñîðòèðîâêà:");
    put_array(work, n);

    copy_array(base, work, n);
    sort_kokteil(work, n);
    puts("Øåéêåðíàÿ ñîðòèðîâêà:");
    put_array(work, n);

    copy_array(base, work, n);
    sort_select(work, n);
    puts("Ñîðòèðîâêà ïðîñòûì âûáîðîì:");
    put_array(work, n);

    copy_array(base, work, n);
    sort_insert(work, n);
    puts("Ñîðòèðîâêà âñòàâêàìè:");
    put_array(work, n);

    free(base);
    free(work);
    printf("\n");
}

void task_two() {
    int size;
    puts("Ââåäèòå ðàçìåð ìàññèâà äëÿ çàìåðà âðåìåíè:");
    scanf("%d", &size);

    if (size <= 0) {
        return;
    }

    int* ptrarr = (int*)malloc(size * sizeof(int));
    if (ptrarr == NULL) {
        return;
    }

    full_array(ptrarr, size);

    clock_t t = clock();
    sort_insert(ptrarr, size);
    double elapsed = (clock() - t) * 1. / CLOCKS_PER_SEC;

    printf("Âðåìÿ ñîðòèðîâêè âñòàâêàìè (%d ýëåìåíòîâ): %.6lf ñåê.\n\n", size, elapsed);

    free(ptrarr);
}

void task_three() {
    int sizes[3] = { 100, 1000, 10000 };

    puts("Âû÷èñëèòåëüíûé ýêñïåðèìåíò (âðåìÿ â ñåêóíäàõ):");
    printf("%10s | %12s | %12s | %12s | %12s\n", "Ðàçìåð", "Ïóçûðüêîâàÿ", "Øåéêåðíàÿ", "Âûáîðîì", "Âñòàâêàìè");
    printf("-----------+--------------+--------------+--------------+-------------\n");

    for (int s = 0; s < 3; s++) {
        int n = sizes[s];
        int* base = (int*)malloc(n * sizeof(int));
        int* work = (int*)malloc(n * sizeof(int));

        if (base == NULL || work == NULL) {
            free(base);
            free(work);
            return;
        }

        full_array(base, n);

        copy_array(base, work, n);
        clock_t t = clock();
        sort_bubble(work, n);
        double t_bubble = (clock() - t) * 1. / CLOCKS_PER_SEC;

        copy_array(base, work, n);
        t = clock();
        sort_kokteil(work, n);
        double t_kokteil = (clock() - t) * 1. / CLOCKS_PER_SEC;

        copy_array(base, work, n);
        t = clock();
        sort_select(work, n);
        double t_select = (clock() - t) * 1. / CLOCKS_PER_SEC;

        copy_array(base, work, n);
        t = clock();
        sort_insert(work, n);
        double t_insert = (clock() - t) * 1. / CLOCKS_PER_SEC;

        printf("%10d | %12.6lf | %12.6lf | %12.6lf | %12.6lf\n", n, t_bubble, t_kokteil, t_select, t_insert);

        free(base);
        free(work);
    }
    printf("\n");
}
