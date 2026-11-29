#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#include <locale.h>

typedef struct {
    int number;              // номер поезда
    char dest[64];           // пункт назначения
    int arr_h, arr_m;        // время прибытия (часы, минуты)
    char origin[64];         // пункт отбытия
    int dep_h, dep_m;        // время отбытия (часы, минуты)
} Train;

void input_train(Train* t) {
    printf("номер поезда: ");
    scanf("%d", &t->number);
    getchar();
    printf("Пункт прибытия: ");
    fgets(t->dest, sizeof(t->dest), stdin);
    t->dest[strcspn(t->dest, "\n")] = '\0';
    printf("Время прибытия (чч:мм): ");
    scanf("%d:%d", &t->arr_h, &t->arr_m);
    getchar();
    printf("Пункт отбытия: ");
    fgets(t->origin, sizeof(t->origin), stdin);
    printf("Время отбытия (чч:мм): ");
    scanf("%d:%d", &t->dep_h, &t->dep_m);
    getchar();
}


int travel_minutes(const Train* t) {
    int arr = t->arr_h * 60 + t->arr_m;
    int dep = t->dep_h * 60 + t->dep_m;
    int diff = arr - dep;
    if (diff < 0) diff += 24 * 60;
    return diff;
}

void print_train(const Train* t, int i) {
    printf("%d) №%-3d %-20s %02d:%02d -> %-20s %02d:%02d  (%d ч %d мин)\n",
        i, t->number, t->origin, t->dep_h, t->dep_m,
        t->dest, t->arr_h, t->arr_m,
        travel_minutes(t) / 60, travel_minutes(t) % 60);
}

int main(void) {
    setlocale(LC_ALL, ".UTF8");
    int n;
    printf("Сколько поездов? ");
    scanf("%d", &n);
    getchar();

    Train trains[100];
    for (int i = 0; i < n; i++) {
        printf("\n--- Поезд %d ---\n", i + 1);
        input_train(&trains[i]);
    }

    const int LIMIT = 7 * 60 + 20; 

    printf("\n=== Поезда, время в пути более 7:20 ===\n");
    int found = 0;
    for (int i = 0; i < n; i++) {
        if (travel_minutes(&trains[i]) > LIMIT) {
            print_train(&trains[i], i + 1);
            found = 1;
        }
    }
    if (!found)
        printf("Таких поездов нет.\n");

    return 0;
}