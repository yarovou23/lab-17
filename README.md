# Домашняя работа 17

## Условие задачи

Провести вычислительный эксперимент по сравнению быстрых сортировок: сортировки Шелла, быстрой сортировки Хоара, сортировки слиянием и функции стандартной библиотеки `sort()` (в языке C используется `qsort()`) для различных размеров выборок — 1000 и 10000 целочисленных значений.

## 1. Алгоритм и блок-схемы

### Алгоритм:

1. Начало.
2. Объявить необходимые переменные и функции сортировки.
3. Задать размеры массивов: 1000 и 10000 элементов.
4. Создать массивы со случайными целыми числами.
5. Скопировать исходный массив для каждого алгоритма.
6. Запустить таймер.
7. Выполнить сортировку выбранным алгоритмом.
8. Остановить таймер и сохранить время выполнения.
9. Повторить измерение 30 раз и вычислить среднее время.
10. Проверить правильность сортировки.
11. Повторить эксперимент для всех четырёх алгоритмов и двух размеров массивов.
12. Вывести результаты в виде таблицы.
13. Конец.

<img width="1880" height="2830" alt="flowchart_sorting_experiment" src="https://github.com/user-attachments/assets/c047939d-ff7a-4370-a11e-e7c36105c33c" />


## 2. Реализация программы

```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define REPEATS 30

typedef void (*SortFunc)(int *, int);

// Сортировка Шелла
void shellSort(int a[], int n) {
    int gap, i, j, temp;

    for (gap = n / 2; gap > 0; gap /= 2) {
        for (i = gap; i < n; i++) {
            temp = a[i];

            for (j = i; j >= gap && a[j - gap] > temp; j -= gap) {
                a[j] = a[j - gap];
            }

            a[j] = temp;
        }
    }
}

// Быстрая сортировка
void quickSortRec(int a[], int left, int right) {
    int i = left;
    int j = right;
    int pivot = a[left + (right - left) / 2];

    while (i <= j) {
        while (a[i] < pivot) {
            i++;
        }

        while (a[j] > pivot) {
            j--;
        }

        if (i <= j) {
            int temp = a[i];
            a[i] = a[j];
            a[j] = temp;

            i++;
            j--;
        }
    }

    if (left < j) {
        quickSortRec(a, left, j);
    }

    if (i < right) {
        quickSortRec(a, i, right);
    }
}

void quickSort(int a[], int n) {
    if (n > 1) {
        quickSortRec(a, 0, n - 1);
    }
}

// Сортировка слиянием
void merge(int a[], int temp[], int left, int mid, int right) {
    int i = left;
    int j = mid + 1;
    int k = left;

    while (i <= mid && j <= right) {
        if (a[i] <= a[j]) {
            temp[k++] = a[i++];
        } else {
            temp[k++] = a[j++];
        }
    }

    while (i <= mid) {
        temp[k++] = a[i++];
    }

    while (j <= right) {
        temp[k++] = a[j++];
    }

    for (i = left; i <= right; i++) {
        a[i] = temp[i];
    }
}

void mergeRec(int a[], int temp[], int left, int right) {
    if (left >= right) {
        return;
    }

    int mid = left + (right - left) / 2;

    mergeRec(a, temp, left, mid);
    mergeRec(a, temp, mid + 1, right);

    merge(a, temp, left, mid, right);
}

void mergeSort(int a[], int n) {
    int *temp;

    if (n < 2) {
        return;
    }

    temp = (int *)malloc(n * sizeof(int));

    if (temp == NULL) {
        printf("Ошибка выделения памяти\n");
        exit(1);
    }

    mergeRec(a, temp, 0, n - 1);

    free(temp);
}

// Функция сравнения для qsort
int compareInts(const void *x, const void *y) {
    int a = *(const int *)x;
    int b = *(const int *)y;

    return (a > b) - (a < b);
}

// Стандартная сортировка
void librarySort(int a[], int n) {
    qsort(a, n, sizeof(int), compareInts);
}

// Проверка правильности сортировки
int isSorted(int a[], int n) {
    int i;

    for (i = 1; i < n; i++) {
        if (a[i - 1] > a[i]) {
            return 0;
        }
    }

    return 1;
}

// Измерение среднего времени сортировки
double measure(SortFunc sort, const int source[], int n) {
    int *a = (int *)malloc(n * sizeof(int));
    int r;
    clock_t start, finish;
    double total = 0.0;

    if (a == NULL) {
        printf("Ошибка выделения памяти\n");
        exit(1);
    }

    for (r = 0; r < REPEATS; r++) {
        int i;

        for (i = 0; i < n; i++) {
            a[i] = source[i];
        }

        start = clock();
        sort(a, n);
        finish = clock();

        total += (double)(finish - start) * 1000.0 / CLOCKS_PER_SEC;
    }

    if (!isSorted(a, n)) {
        printf("Ошибка сортировки\n");
        exit(1);
    }

    free(a);

    return total / REPEATS;
}

int main() {
    int sizes[] = {1000, 10000};
    int s, i;

    srand(42);

    printf("Среднее время сортировки за %d запусков (мс):\n", REPEATS);
    printf("Размер\tШелла\tБыстрая\tСлиянием\tqsort\n");

    for (s = 0; s < 2; s++) {
        int n = sizes[s];

        int *source = (int *)malloc(n * sizeof(int));

        if (source == NULL) {
            return 1;
        }

        for (i = 0; i < n; i++) {
            source[i] = rand() % 100001 - 50000;
        }

        printf("%d\t%.3f\t%.3f\t%.3f\t%.3f\n",
            n,
            measure(shellSort, source, n),
            measure(quickSort, source, n),
            measure(mergeSort, source, n),
            measure(librarySort, source, n)
        );

        free(source);
    }

    return 0;
}
```

## 3. Результаты работы программы

### Случай 1

Размер массива — 1000 элементов.

```text
Среднее время сортировки за 30 запусков (мс):
Размер  Шелла   Быстрая  Слиянием  qsort
1000    0.027   0.012    0.024     0.048
```

### Случай 2

Размер массива — 10000 элементов.

```text
Среднее время сортировки за 30 запусков (мс):
Размер  Шелла   Быстрая  Слиянием  qsort
10000   0.768   0.639    0.584     0.866
```

*Примечание: время выполнения зависит от компьютера, компилятора и настроек сборки. Приведённые значения получены в одном тестовом запуске и могут отличаться на другом устройстве.*

## 4. Вывод

Я написал консольную программу на языке C с реализацией сортировки Шелла, быстрой сортировки Хоара, сортировки слиянием и стандартной функции qsort(). Провёл вычислительный эксперимент, сравнил среднее время работы алгоритмов на массивах из 1000 и 10000 целочисленных элементов. По результатам эксперимента можно сделать вывод, что на использованных тестовых данных быстрая сортировка и сортировка слиянием показали хорошие результаты по скорости выполнения.

## 5. Информация о разработчике

**ФИО:** Пьянков Ярослав Олегович  
**Группа:** бТИИ-261
