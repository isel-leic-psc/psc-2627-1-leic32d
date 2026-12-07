#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <dlfcn.h>
#include <ctype.h>

#define MAX_FIGURES 32

#define LINE_SIZE 128
#define NAME_SIZE 32
#define LIBNAME_SIZE 256

struct figure {
    char name[NAME_SIZE];
    void * handle;
    int (*oper)(const char * line);
};

static struct figure figures[MAX_FIGURES];
static size_t figure_count = 0;

bool handle_figure(const char * name, const char * line);
struct figure * get_figure(const char * name);
struct figure * load_figure(const char * name);

int main(void) {
    size_t line_num = 0;
    char line[LINE_SIZE];
    while (fgets(line, LINE_SIZE, stdin)) {
        line_num += 1;

        char * line_nl = strchr(line, '\n');
        if (line_nl != NULL) {
            *line_nl = '\0';
        } else if (!feof(stdin)) {
            fprintf(stderr, "!! Line %zu: line too long\n", line_num);
            return -1;
        }

        char name[NAME_SIZE], delimiter;
        int fields = sscanf(line, " %31[A-Z] %c", name, &delimiter);
        if (fields == EOF)  /* Ignore blank lines. */
            continue;
        if (fields != 2 || delimiter != '{') {
            fprintf(stderr, "!! Line %zu: invalid figure definition\n", line_num);
            return -1;
        }

        if (!handle_figure(name, line)) {
            puts(line);
        }
    }
    return ferror(stdin) ? -1 : 0;
}

bool handle_figure(const char * name, const char * line) {
    char lcname[NAME_SIZE];
    size_t i;
    for (i = 0; name[i] != '\0'; i++)
        lcname[i] = tolower((unsigned char)name[i]);
    lcname[i] = '\0';

    struct figure * figure = get_figure(lcname);
    if (figure == NULL) {
        return false;
    }

    return figure->oper(line) == 0;
}

struct figure * get_figure(const char * name) {
    for (size_t fi = 0; fi < figure_count; ++fi) {
        if (strcmp(figures[fi].name, name) == 0) {
            printf(">> FOUND %s\n", name);
            return &figures[fi];
        }
    }
    return load_figure(name);
}

struct figure * load_figure(const char * name) {
    if (figure_count == MAX_FIGURES) {
        fprintf(stderr, "!! Too many figures.\n");
        return NULL;
    }

    const char * dir = getenv("GEOMLIBS");
    if (dir == NULL || *dir == '\0')
        dir = ".";

    char libname[LIBNAME_SIZE];
    int len = snprintf(libname, sizeof(libname), "%s/libg%s.so", dir, name);
    if (len < 0 || (size_t)len >= sizeof(libname)) {
        fprintf(stderr, "!!Library path too long.\n");
        return NULL;
    }

    void * handle = dlopen(libname, RTLD_NOW | RTLD_LOCAL);
    if (handle == NULL) {
        fprintf(stderr, "!! %s\n", dlerror());
        return NULL;
    }

    int (*oper)(const char * line);
    *(void**)(&oper) = dlsym(handle, "geom_oper");
    if (oper == NULL) {
        fprintf(stderr, "!! Missing geom_oper in %s\n", libname);
        dlclose(handle);
        return NULL;
    }

    struct figure * fptr = &figures[figure_count++];

    strcpy(fptr->name, name);
    fptr->handle = handle;
    fptr->oper = oper;

    printf(">> LOADED %s\n", libname);
    return fptr;
}
