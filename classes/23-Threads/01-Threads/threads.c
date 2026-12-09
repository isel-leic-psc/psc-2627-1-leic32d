#include <stdio.h>
#include <unistd.h>
#include <pthread.h>

void *thread_a(void *arg)
{
    puts("UPL");
    sleep(1);
    puts("ISEL");
    sleep(1);
    puts("DEI");
    sleep(1);
    puts("LEIC");

    return NULL;
}

void *thread_b(void *arg)
{
    puts("PSC");
    sleep(1);
    puts("LEIC32D");
    sleep(1);
    puts("Linux");
    sleep(1);
    puts("x86-64");

    return NULL;
}

int main(void)
{
    pthread_t t1, t2;

    pthread_create(&t1, NULL, thread_a, NULL);
    pthread_create(&t2, NULL, thread_b, NULL);

    pthread_join(t1, NULL);
    pthread_join(t2, NULL);

    return 0;
}
