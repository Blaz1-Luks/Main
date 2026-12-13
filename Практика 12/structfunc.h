#ifndef STRUCTFUNC_H
#define STRUCTFUNC_H

struct instrument {
    char type[32];
    char material[24];
    char diapason[48];
    char history[160];
};

void set_instrument(struct instrument *item);

void view_instrument(const struct instrument item);

#endif