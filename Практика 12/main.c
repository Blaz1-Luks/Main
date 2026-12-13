#include <stdio.h>
#include <locale.h>
#include "structfunc.h"

int main(void)
{
    struct instrument group_81_044[10];
    int i;

    setlocale(LC_ALL,"ru_RU.UTF-8");

    for (i = 0; i < 10; i++) {
        fprintf(stderr, "--- Инструмент №%d ---\n", i + 1);
        set_instrument(&group_81_044[i]);
    }

    printf("===== Музыкальные инструменты =====\n\n");
    for (i = 0; i < 10; i++) {
        printf("Инструмент №%d\n", i + 1);
        view_instrument(group_81_044[i]);
        printf("\n");
    }

    return 0;
}