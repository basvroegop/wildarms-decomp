/* util.c -- allocation, files, string vectors and a small hash map for the tools. */
#include "common.h"

#include <dirent.h>
#include <stdarg.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

void die(const char *fmt, ...)
{
    va_list ap;
    va_start(ap, fmt);
    fputs("error: ", stderr);
    vfprintf(stderr, fmt, ap);
    fputc('\n', stderr);
    va_end(ap);
    exit(2);
}

void *xmalloc(size_t n)
{
    void *p = malloc(n ? n : 1);
    if (!p)
        die("out of memory");
    return p;
}

void *xcalloc(size_t n, size_t m)
{
    void *p = calloc(n ? n : 1, m ? m : 1);
    if (!p)
        die("out of memory");
    return p;
}

void *xrealloc(void *p, size_t n)
{
    p = realloc(p, n ? n : 1);
    if (!p)
        die("out of memory");
    return p;
}

char *xstrdup(const char *s) { return xstrndup(s, strlen(s)); }

char *xstrndup(const char *s, size_t n)
{
    char *p = xmalloc(n + 1);
    memcpy(p, s, n);
    p[n] = 0;
    return p;
}

char *xasprintf(const char *fmt, ...)
{
    va_list ap;
    va_start(ap, fmt);
    int n = vsnprintf(NULL, 0, fmt, ap);
    va_end(ap);
    char *p = xmalloc(n + 1);
    va_start(ap, fmt);
    vsnprintf(p, n + 1, fmt, ap);
    va_end(ap);
    return p;
}

uint8_t *read_file(const char *path, size_t *len)
{
    FILE *f = fopen(path, "rb");
    if (!f)
        return NULL;
    fseek(f, 0, SEEK_END);
    long n = ftell(f);
    fseek(f, 0, SEEK_SET);
    uint8_t *p = xmalloc(n + 1);
    if (n > 0 && fread(p, 1, n, f) != (size_t)n)
        die("short read: %s", path);
    fclose(f);
    p[n] = 0;
    if (len)
        *len = n;
    return p;
}

int file_exists(const char *path)
{
    struct stat st;
    return stat(path, &st) == 0;
}

void sv_push(strvec_t *sv, const char *s)
{
    if (sv->n == sv->cap) {
        sv->cap = sv->cap ? sv->cap * 2 : 16;
        sv->v = xrealloc(sv->v, sv->cap * sizeof(char *));
    }
    sv->v[sv->n++] = xstrdup(s);
}

int sv_find(const strvec_t *sv, const char *s)
{
    for (int i = 0; i < sv->n; i++)
        if (strcmp(sv->v[i], s) == 0)
            return i;
    return -1;
}

static int cmp_str(const void *a, const void *b) { return strcmp(*(char *const *)a, *(char *const *)b); }

static void list_rec(const char *dir, const char *const *suffixes, strvec_t *out)
{
    DIR *d = opendir(dir);
    if (!d)
        return;
    struct dirent *de;
    while ((de = readdir(d))) {
        if (de->d_name[0] == '.')
            continue;
        char *p = xasprintf("%s/%s", dir, de->d_name);
        struct stat st;
        if (stat(p, &st) == 0) {
            if (S_ISDIR(st.st_mode)) {
                list_rec(p, suffixes, out);
            } else {
                size_t n = strlen(p);
                for (int i = 0; suffixes[i]; i++) {
                    size_t k = strlen(suffixes[i]);
                    if (n >= k && strcmp(p + n - k, suffixes[i]) == 0) {
                        sv_push(out, p);
                        break;
                    }
                }
            }
        }
        free(p);
    }
    closedir(d);
}

void list_files(const char *dir, const char *const *suffixes, strvec_t *out)
{
    int start = out->n;
    list_rec(dir, suffixes, out);
    qsort(out->v + start, out->n - start, sizeof(char *), cmp_str);
}

static uint32_t hash_str(const char *s)
{
    uint32_t h = 2166136261u;
    while (*s)
        h = (h ^ (uint8_t)*s++) * 16777619u;
    return h;
}

static void map_grow(map_t *m)
{
    int ocap = m->cap;
    char **ok = m->keys;
    void **ov = m->vals;
    m->cap = ocap ? ocap * 2 : 64;
    m->keys = xcalloc(m->cap, sizeof(char *));
    m->vals = xcalloc(m->cap, sizeof(void *));
    m->n = 0;
    for (int i = 0; i < ocap; i++)
        if (ok[i])
            map_put(m, ok[i], ov[i]);
    free(ok);
    free(ov);
}

void map_put(map_t *m, const char *key, void *val)
{
    if ((m->n + 1) * 2 > m->cap)
        map_grow(m);
    uint32_t i = hash_str(key) & (m->cap - 1);
    while (m->keys[i]) {
        if (strcmp(m->keys[i], key) == 0) {
            m->vals[i] = val;
            return;
        }
        i = (i + 1) & (m->cap - 1);
    }
    m->keys[i] = xstrdup(key);
    m->vals[i] = val;
    m->n++;
}

static int map_slot(const map_t *m, const char *key)
{
    if (!m->cap)
        return -1;
    uint32_t i = hash_str(key) & (m->cap - 1);
    while (m->keys[i]) {
        if (strcmp(m->keys[i], key) == 0)
            return (int)i;
        i = (i + 1) & (m->cap - 1);
    }
    return -1;
}

void *map_get(const map_t *m, const char *key)
{
    int i = map_slot(m, key);
    return i < 0 ? NULL : m->vals[i];
}

int map_has(const map_t *m, const char *key) { return map_slot(m, key) >= 0; }

void read_name_list(const char *path, strvec_t *out)
{
    char *t = (char *)read_file(path, NULL);
    if (!t)
        return;
    for (char *line = strtok(t, "\n"); line; line = strtok(NULL, "\n")) {
        char *h = strchr(line, '#');
        if (h)
            *h = 0;
        char *s = line;
        while (*s == ' ' || *s == '\t' || *s == '\r')
            s++;
        char *e = s + strlen(s);
        while (e > s && (e[-1] == ' ' || e[-1] == '\t' || e[-1] == '\r'))
            e--;
        if (e > s) {
            char *name = xstrndup(s, e - s);
            sv_push(out, name);
            free(name);
        }
    }
    free(t);
}
