#include <stdio.h>
#include <locale.h>
#include <windows.h>

#define N 10  

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    setlocale(LC_ALL, "Rus");

    int arr[N];  

    printf("Введите %d элементов массива:\n", N);
    for (int i = 0; i < N; i++) {
        printf("Элемент [%d]: ", i);
        scanf_s("%d", &arr[i]);
    }

    printf("\nВведенный массив: ");
    for (int i = 0; i < N; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    int lastIndex = -1;

    for (int i = 0; i < N; i++) {
        if (arr[i] < 0 && arr[i] % 3 == 0) {
            lastIndex = i; 
        }
    }

    if (lastIndex != -1) {
        printf("\nПоследний отрицательный элемент, делящийся на 3: ");
        printf("arr[%d] = %d\n", lastIndex, arr[lastIndex]);
    }
    else {
        printf("\nВ массиве нет отрицательных элементов, делящихся на 3 без остатка.\n");
    }

    return 0;
}