#include <stdio.h>
#include <dlfcn.h>

int main(void)
{
    void *libtemp;
    double (*celsius_to_fahrenheit)(double);
    double (*fahrenheit_to_celsius)(double);

    libtemp = dlopen("./libtemperature.so", RTLD_NOW);
    if (libtemp == NULL) {
        fprintf(stderr, "%s\n", dlerror());
        return 1;
    }

    celsius_to_fahrenheit = dlsym(libtemp, "celsius_to_fahrenheit");
    if (celsius_to_fahrenheit == NULL) {
        fprintf(stderr, "%s\n", dlerror());
        dlclose(libtemp);
        return 1;
    }

    fahrenheit_to_celsius = dlsym(libtemp, "fahrenheit_to_celsius");
    if (fahrenheit_to_celsius == NULL) {
        fprintf(stderr, "%s\n", dlerror());
        dlclose(libtemp);
        return 1;
    }

    printf("0 C   = %.1f F\n", celsius_to_fahrenheit(0));
    printf("100 C = %.1f F\n", celsius_to_fahrenheit(100));
    printf("68 F  = %.1f C\n", fahrenheit_to_celsius(68));

    dlclose(libtemp);
    return 0;
}
