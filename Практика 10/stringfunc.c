#include <stdio.h>
#include <stdlib.h>
#include "stringfunc.h"
static int my_is_space(int c) {
    return c == ' ' || c == '\t' || c == '\n' || c == '\r';
}

static int my_is_digit(int c) {
    return c >= '0' && c <= '9';
}

static size_t my_len(const char *s) {
    size_t n = 0;
    while (s[n] != '\0') n++;
    return n;
}

static void my_copy(char *dst, const char *src, size_t n) {
    size_t k;
    for (k = 0; k < n; k++) dst[k] = src[k];
}

static long utf8_decode(const unsigned char *s, int *len) {
    unsigned char b = s[0];
    if (b < 0x80) { *len = 1; return (long)b; }
    if ((b & 0xE0) == 0xC0 && (s[1] & 0xC0) == 0x80) {
        *len = 2;
        return ((long)(b & 0x1F) << 6) | (s[1] & 0x3F);
    }
    if ((b & 0xF0) == 0xE0 && (s[1] & 0xC0) == 0x80 &&
        (s[2] & 0xC0) == 0x80) {
        *len = 3;
        return ((long)(b & 0x0F) << 12) | ((long)(s[1] & 0x3F) << 6) |
               (s[2] & 0x3F);
    }
    if ((b & 0xF8) == 0xF0 && (s[1] & 0xC0) == 0x80 &&
        (s[2] & 0xC0) == 0x80 && (s[3] & 0xC0) == 0x80) {
        *len = 4;
        return ((long)(b & 0x07) << 18) | ((long)(s[1] & 0x3F) << 12) |
               ((long)(s[2] & 0x3F) << 6) | (s[3] & 0x3F);
    }
    *len = 1;
    return (long)b;
}

static int utf8_encode(long cp, unsigned char *out) {
    if (cp < 0x80) { out[0] = (unsigned char)cp; return 1; }
    if (cp < 0x800) {
        out[0] = (unsigned char)(0xC0 | (cp >> 6));
        out[1] = (unsigned char)(0x80 | (cp & 0x3F));
        return 2;
    }
    if (cp < 0x10000) {
        out[0] = (unsigned char)(0xE0 | (cp >> 12));
        out[1] = (unsigned char)(0x80 | ((cp >> 6) & 0x3F));
        out[2] = (unsigned char)(0x80 | (cp & 0x3F));
        return 3;
    }
    out[0] = (unsigned char)(0xF0 | (cp >> 18));
    out[1] = (unsigned char)(0x80 | ((cp >> 12) & 0x3F));
    out[2] = (unsigned char)(0x80 | ((cp >> 6) & 0x3F));
    out[3] = (unsigned char)(0x80 | (cp & 0x3F));
    return 4;
}

static int my_is_letter(long cp) {
    if ((cp >= 'A' && cp <= 'Z') || (cp >= 'a' && cp <= 'z')) return 1;
    if (cp >= 0x0410 && cp <= 0x044F) return 1; /* А..я */
    if (cp == 0x0401 || cp == 0x0451) return 1; /* Ё, ё */
    return 0;
}

static unsigned char *read_all_input(size_t *len) {
    size_t cap = 1 << 16, used = 0;
    unsigned char *buf = malloc(cap + 4);
    if (buf == NULL) return NULL;
    for (;;) {
        size_t got;
        if (used == cap) {
            unsigned char *nb;
            cap *= 2;
            nb = realloc(buf, cap + 4);
            if (nb == NULL) { free(buf); return NULL; }
            buf = nb;
        }
        got = fread(buf + used, 1, cap - used, stdin);
        used += got;
        if (got == 0) {
            if (ferror(stdin)) { free(buf); return NULL; }
            break;
        }
    }
    buf[used] = '\0';
    buf[used + 1] = '\0';
    buf[used + 2] = '\0';
    buf[used + 3] = '\0';
    *len = used;
    return buf;
}

int run_freq_table(void) {
    size_t n, i = 0, cap = 64, m = 0, k;
    long *cps, *cnt;
    unsigned char *buf = read_all_input(&n);
    if (buf == NULL) return ERR_IO;
    cps = malloc(cap * sizeof(long));
    cnt = malloc(cap * sizeof(long));
    if (cps == NULL || cnt == NULL) {
        free(buf); free(cps); free(cnt);
        return ERR_IO;
    }
    while (i < n) {
        int l;
        long cp = utf8_decode(buf + i, &l);
        size_t last = (m > 0) ? m - 1 : 0;
        if (m > 0 && cps[last] == cp) {
            cnt[last]++;
        } else {
            for (k = 0; k < m; k++)
                if (cps[k] == cp) break;
            if (k == m) {
                if (m == cap) {
                    long *nc, *nt;
                    cap *= 2;
                    nc = realloc(cps, cap * sizeof(long));
                    if (nc == NULL) {
                        free(buf); free(cps); free(cnt);
                        return ERR_IO;
                    }
                    cps = nc;
                    nt = realloc(cnt, cap * sizeof(long));
                    if (nt == NULL) {
                        free(buf); free(cps); free(cnt);
                        return ERR_IO;
                    }
                    cnt = nt;
                }
                cps[m] = cp;
                cnt[m] = 0;
                m++;
            }
            cnt[k]++;
        }
        i += (size_t)l;
    }
    for (i = 1; i < m; i++) {
        long cpc = cps[i], ctc = cnt[i];
        size_t j = i;
        while (j > 0 && cps[j - 1] > cpc) {
            cps[j] = cps[j - 1];
            cnt[j] = cnt[j - 1];
            j--;
        }
        cps[j] = cpc;
        cnt[j] = ctc;
    }
    for (k = 0; k < m; k++) {
        if (cps[k] == '\n')      fputs("\\n", stdout);
        else if (cps[k] == '\t') fputs("\\t", stdout);
        else if (cps[k] == '\r') fputs("\\r", stdout);
        else {
            unsigned char tmp[4];
            int l = utf8_encode(cps[k], tmp);
            fwrite(tmp, 1, (size_t)l, stdout);
        }
        putchar('\t');
        printf("%ld\n", cnt[k]);
    }
    free(cps); free(cnt); free(buf);
    return ERR_OK;
}

int run_add_dots(void) {
    size_t n, i = 0, line_start = 0, tmp_cap = 0;
    long added = 0;
    unsigned char *buf = read_all_input(&n);
    char *tmp = NULL;
    if (buf == NULL) return ERR_IO;
    while (i <= n) {
        int at_end = (i == n);
        if (at_end || buf[i] == '\n') {
            size_t seg = i - line_start, len, j;
            int has_nonspace = 0, ends_with_dot = 0;
            if (seg + 1 > tmp_cap) {
                char *nt;
                tmp_cap = (seg + 1) * 2;
                nt = realloc(tmp, tmp_cap);
                if (nt == NULL) { free(buf); free(tmp); return ERR_IO; }
                tmp = nt;
            }
            my_copy(tmp, (const char *)(buf + line_start), seg);
            tmp[seg] = '\0';
            len = my_len(tmp);
            j = len;
            while (j > 0) {
                j--;
                if (!my_is_space((unsigned char)tmp[j])) {
                    has_nonspace = 1;
                    ends_with_dot = (tmp[j] == '.');
                    break;
                }
            }
            fwrite(tmp, 1, len, stdout);
            if (has_nonspace && !ends_with_dot) {
                putchar('.');
                added++;
            }
            if (!at_end) putchar('\n');
            line_start = i + 1;
        }
        if (at_end) break;
        i++;
    }
    
    if (n > 0 && buf[n - 1] != '\n') putchar('\n');
    printf("%ld\n", added);
    free(tmp); free(buf);
    return ERR_OK;
}

int run_replace_repeats(void) {
    size_t n, i = 0, seen_cap = 16, seen_cnt = 0;
    long *seen;
    unsigned char *buf = read_all_input(&n);
    if (buf == NULL) return ERR_IO;
    seen = malloc(seen_cap * sizeof(long));
    if (seen == NULL) { free(buf); return ERR_IO; }
    while (i < n) {
        int l;
        long cp = utf8_decode(buf + i, &l);
        if (my_is_letter(cp) || my_is_digit(cp)) {
            if (my_is_letter(cp)) {
                size_t k;
                int repeated = 0;
                for (k = 0; k < seen_cnt; k++)
                    if (seen[k] == cp) { repeated = 1; break; }
                if (repeated) {
                    putchar('-');
                } else {
                    fwrite(buf + i, 1, (size_t)l, stdout);
                    if (seen_cnt == seen_cap) {
                        long *ns;
                        seen_cap *= 2;
                        ns = realloc(seen, seen_cap * sizeof(long));
                        if (ns == NULL) {
                            free(buf); free(seen);
                            return ERR_IO;
                        }
                        seen = ns;
                    }
                    seen[seen_cnt++] = cp;
                }
            } else {
                fwrite(buf + i, 1, (size_t)l, stdout);
            }
        } else {
            fwrite(buf + i, 1, (size_t)l, stdout);
            seen_cnt = 0;
        }
        i += (size_t)l;
    }
    free(seen); free(buf);
    return ERR_OK;
}

int run_letters_to_binary(void) {
    size_t n, i = 0;
    unsigned char *buf = read_all_input(&n);
    if (buf == NULL) return ERR_IO;
    while (i < n) {
        int l, b;
        long cp = utf8_decode(buf + i, &l);
        if (my_is_letter(cp)) {
            for (b = 0; b < l; b++) {
                int bit;
                unsigned char byte = buf[i + b];
                for (bit = 7; bit >= 0; bit--)
                    putchar((byte >> bit) & 1 ? '1' : '0');
            }
        } else {
            fwrite(buf + i, 1, (size_t)l, stdout);
        }
        i += (size_t)l;
    }
    free(buf);
    return ERR_OK;
}