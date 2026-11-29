#include <stdio.h>
#include "stringfunc.h"

static int my_str_equal(const char *a, const char *b){
    size_t i = 0;
    while (a[i] != '\0' && b[i] != '\0'){
        if (a[i] != b[i]) return 0;
        i++;
    }
    return a[i] == '\0' && b[i] == '\0';
}

int main(int argc, char **argv){
    int rc;
    if (argc<2){
        fprintf(stderr, "Используйте: ./main (маршрут) [параметр] input output\n");
        return 2;
    }
    if (argc > 2) {
        fprintf(stderr, "Ошибка: маршрут не требует параметра\n");
        return 2;
    }
    if (my_str_equal(argv[1], "1")) {
        rc = run_freq_table();
    } else if (my_str_equal(argv[1], "2/8")) {
        rc = run_add_dots();
    } else if (my_str_equal(argv[1], "3/10")) {
        rc = run_replace_repeats();
    } else if (my_str_equal(argv[1], "4/6")) {
        rc = run_letters_to_binary();
    } else {
        fprintf(stderr, "Ошибка: маршрут не входит в вариант (1, 2/8, 3/10, 4/6)\n");
        return 4;
    }
    return rc;
}