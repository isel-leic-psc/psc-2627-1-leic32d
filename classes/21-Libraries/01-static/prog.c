#include <stdio.h>
#include "temperature.h"

int main(void)
{
    printf("0 C   = %.1f F\n", celsius_to_fahrenheit(0));
    printf("100 C = %.1f F\n", celsius_to_fahrenheit(100));
    printf("68 F  = %.1f C\n", fahrenheit_to_celsius(68));
    return 0;
}
