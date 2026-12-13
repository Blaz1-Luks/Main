#include <stdio.h>
#include "structfunc.h"

void set_instrument(struct instrument *item)
{
    fprintf(stderr, "Тип инструмента: ");
    scanf(" %31[^\n]", item->type);

    fprintf(stderr, "Материал изготовления: ");
    scanf(" %23[^\n]", item->material);

    fprintf(stderr, "Диапазон звучания: ");
    scanf(" %47[^\n]", item->diapason);

    fprintf(stderr, "История создания: ");
    scanf(" %159[^\n]", item->history);
}

void view_instrument(const struct instrument item)
{
    printf("  Тип инструмента:      %s\n", item.type);
    printf("  Материал изготовления:%s\n", item.material);
    printf("  Диапазон звучания:    %s\n", item.diapason);
    printf("  История создания:     %s\n", item.history);
}