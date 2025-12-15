#include <stdio.h>
#include <string.h>
#include <locale.h>
#include <stdlib.h>
#include <windows.h> 

typedef struct {
    int Number;
    char TimeDeparture[6];    
    char TimeArrival[6];      
    char Direction[50];
    char Model[30];
    int Distance;
} Flight;

int calculateFlightDuration(const char* departure, const char* arrival) {
    int depHours, depMinutes;
    int arrHours, arrMinutes;

    if (sscanf(departure, "%d:%d", &depHours, &depMinutes) != 2) {
        printf("Ошибка: некорректный формат времени вылета: %s\n", departure);
        return 0;
    }

    if (sscanf(arrival, "%d:%d", &arrHours, &arrMinutes) != 2) {
        printf("Ошибка: некорректный формат времени прилета: %s\n", arrival);
        return 0;
    }

    if (depHours < 0 || depHours > 23 || depMinutes < 0 || depMinutes > 59 ||
        arrHours < 0 || arrHours > 23 || arrMinutes < 0 || arrMinutes > 59) {
        printf("Ошибка: некорректное время\n");
        return 0;
    }

    int depTotalMinutes = depHours * 60 + depMinutes;
    int arrTotalMinutes = arrHours * 60 + arrMinutes;

    if (arrTotalMinutes < depTotalMinutes) {
        arrTotalMinutes += 24 * 60; 
    }

    return arrTotalMinutes - depTotalMinutes;
}

void printFlight(const Flight* flight) {
    printf("Номер рейса: %d\n", flight->Number);
    printf("Время вылета: %s\n", flight->TimeDeparture);
    printf("Время прилета: %s\n", flight->TimeArrival);
    printf("Направление: %s\n", flight->Direction);
    printf("Марка самолета: %s\n", flight->Model);
    printf("Расстояние: %d км\n", flight->Distance);

    int duration = calculateFlightDuration(flight->TimeDeparture, flight->TimeArrival);
    printf("Длительность полета: %d ч %d мин\n", duration / 60, duration % 60);
}

int main() {
    SetConsoleCP(1251);    
    SetConsoleOutputCP(1251); 
    setlocale(LC_ALL, "Rus");

    int numFlights;

    printf("Введите количество рейсов: ");
    scanf("%d", &numFlights);

    Flight* flights = (Flight*)malloc(numFlights * sizeof(Flight));

    if (flights == NULL) {
        printf("Ошибка выделения памяти\n");
        return 1;
    }


    while (getchar() != '\n');

    for (int i = 0; i < numFlights; i++) {
        printf("\n--- Рейс %d ---\n", i + 1);

        printf("Введите номер рейса: ");
        scanf("%d", &flights[i].Number);

        printf("Введите время вылета (например, 14:30): ");
        scanf("%s", flights[i].TimeDeparture);

        printf("Введите время прилета (например, 18:45): ");
        scanf("%s", flights[i].TimeArrival);

        printf("Введите направление: ");
        scanf(" %[^\n]", flights[i].Direction);

        printf("Введите марку самолета: ");
        scanf(" %[^\n]", flights[i].Model);

        printf("Введите расстояние (км): ");
        scanf("%d", &flights[i].Distance);
    }
        while (getchar() != '\n'); // Очистка буфера

    printf("\n Все рейсы \n");
    for (int i = 0; i < numFlights; i++) {
        printFlight(&flights[i]);
    }
    printf("\n____________________________\n");

    int maxDuration = -1;
    int maxIndex = 0;

    for (int i = 0; i < numFlights; i++) {
        int duration = calculateFlightDuration(flights[i].TimeDeparture, flights[i].TimeArrival);

        if (duration > maxDuration) {
            maxDuration = duration;
            maxIndex = i;
        }
    }

    printf("\n Рейс с максимальной длительностью: \n");
    printFlight(&flights[maxIndex]);

    free(flights);

    return 0;
}