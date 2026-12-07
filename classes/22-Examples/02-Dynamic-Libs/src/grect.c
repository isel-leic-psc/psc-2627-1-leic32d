#include <stdio.h>

int geom_oper(const char * line) {
    double x, y, width, length;
    int end = 0;

    if (sscanf(line, " RECT { %lf , %lf , %lf , %lf } %n",
               &x, &y, &width, &length, &end) != 4 ||
        end == 0 || line[end] != '\0') {
        return -1;
    }

    printf("Rectangle: (x, y) = (%g, %g); width = %g; length = %g; area = %g\n",
           x, y, width, length, width * length);
    return 0;
}
