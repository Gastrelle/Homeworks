#include <stdio.h>
#include <locale.h>
#include <windows.h>

#define N 10  

int findDifferenceInRange(int* arr, int size, int K, int L) {
    if (K < 0 || L >= size || K > L) {
        printf("Ошибка: некорректный диапазон индексов!\n");
        return 0;
    }

    int min = arr[K];
    int max = arr[K];

    for (int i = K; i <= L; i++) {
        if (arr[i] < min) {
            min = arr[i];
        }
        if (arr[i] > max) {
            max = arr[i];
        }
    }
    return max - min;
}

void printArray(int* arr, int size) {
    printf("Массив: ");
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    setlocale(LC_ALL, "Rus");

    int arr[N];  

    printf("Введите %d элементов массива:\n", N);
    for (int i = 0; i < N; i++) {
        printf("Элемент [%d]: ", i);
        scanf("%d", &arr[i]);
    }

    printArray(arr, N);

    int K, L;

    printf("\nВведите начало диапазона K (0-%d): ", N - 1);
    scanf("%d", &K);

    printf("Введите конец диапазона L (%d-%d): ", K, N - 1);
    scanf("%d", &L);

    int difference = findDifferenceInRange(arr, N, K, L);

    if (difference >= 0) {  
        printf("\nРазница между максимальным и минимальным в диапазоне [%d; %d]: %d\n",
            K, L, difference);
    }
    return 0;
}