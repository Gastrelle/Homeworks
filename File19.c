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

//запись массива
int writeFlightsToFile(char* filename, Flight* flights, int size) {
    FILE* out;

    // открываем файл для записи
    if ((out = fopen(filename, "wt")) == NULL) {
        printf("Ошибка открытия файла для записи\n");
        return 0;
    }

    // запись данных в файл
    fprintf(out, "Данные об авиарейсах\n");
    fprintf(out, "Количество рейсов: %d\n\n", size);

    for (int i = 0; i < size; i++) {
        fprintf(out, "Рейс %d:\n", i + 1);
        fprintf(out, "  Номер рейса: %d\n", flights[i].Number);
        fprintf(out, "  Время вылета: %s\n", flights[i].TimeDeparture);
        fprintf(out, "  Время прилета: %s\n", flights[i].TimeArrival);
        fprintf(out, "  Направление: %s\n", flights[i].Direction);
        fprintf(out, "  Марка самолета: %s\n", flights[i].Model);
        fprintf(out, "  Расстояние: %d км\n", flights[i].Distance);

        // вычисляем длительность
        int duration = calculateFlightDuration(flights[i].TimeDeparture, flights[i].TimeArrival);
        fprintf(out, "  Длительность полета: %d ч %d мин\n", duration / 60, duration % 60);
        fprintf(out, "--------------------------------\n");
    }

    fclose(out);
    return 1;
}

// функция для записи в компактном формате (для возможности чтения обратно)
int writeFlightsToFileCompact(char* filename, Flight* flights, int size) {
    FILE* out;

    if ((out = fopen(filename, "wt")) == NULL) {
        printf("Ошибка открытия файла для записи\n");
        return 0;
    }

    fprintf(out, "%d\n", size);

    for (int i = 0; i < size; i++) {
        fprintf(out, "%d;%s;%s;%s;%s;%d\n",
            flights[i].Number,
            flights[i].TimeDeparture,
            flights[i].TimeArrival,
            flights[i].Direction,
            flights[i].Model,
            flights[i].Distance);
    }

    fclose(out);
    return 1;
}

int calculateFlightDuration(const char* departure, const char* arrival) {
    int depHours, depMinutes;
    int arrHours, arrMinutes;

    if (sscanf(departure, "%d:%d", &depHours, &depMinutes) != 2) {
        return 0;
    }

    if (sscanf(arrival, "%d:%d", &arrHours, &arrMinutes) != 2) {
        return 0;
    }

    if (depHours < 0 || depHours > 23 || depMinutes < 0 || depMinutes > 59 ||
        arrHours < 0 || arrHours > 23 || arrMinutes < 0 || arrMinutes > 59) {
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

    while (getchar() != '\n');

    printf("\n Все рейсы: \n");
    for (int i = 0; i < numFlights; i++) {
        printf("\n--- Рейс %d ---\n", i + 1);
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

    printf("\n Рейс с наибольшей длительностью \n");
    printFlight(&flights[maxIndex]);

    // ЗАПИСЬ В ФАЙЛ
    printf("\n Запись в файл\n");

    // Запись в читаемом формате
    if (writeFlightsToFile("flights.txt", flights, numFlights)) {
        printf("Данные записаны в файл 'flights.txt' (читаемый формат)\n");
    }

    // Запись в компактном формате
    if (writeFlightsToFileCompact("flights_compact.txt", flights, numFlights)) {
        printf("Данные записаны в файл 'flights_compact.txt' (компактный формат)\n");
    }

    free(flights);

    return 0;
}