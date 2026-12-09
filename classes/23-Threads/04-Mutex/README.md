# ISEL · LEIC
## Programação de Sistemas de Computadores  

### Exclusão mútua no acesso a estado partilhado

Este exemplo resolve o problema apresentado em `02-Counter`, desta vez recorrendo a um mutex (*mutual exclusion*).

A variável global `counter` é uma variável normal do tipo `uint64_t`. O acesso concorrente à variável é protegido por um mutex, partilhado pelos quatro fios de execução:

```c
pthread_mutex_lock(&mutex);
counter++;
pthread_mutex_unlock(&mutex);
```

O código compreendido entre a aquisição e a libertação do mutex constitui uma secção crítica. Apenas um fio de execução de cada vez pode executar essa secção crítica, uma vez que todos utilizam o mesmo mutex.

- `pthread_mutex_lock` adquire o mutex, esperando, se necessário, que este seja libertado.
- `pthread_mutex_unlock` liberta o mutex, permitindo que outro fio de execução o adquira.
- `pthread_mutex_destroy` destrói o mutex, neste exemplo depois de todas as threads terem terminado.

Ao contrário do mecanismo utilizado em `03-Atomic`, que garante a atomicidade de uma operação sobre uma variável, um mutex permite proteger uma sequência arbitrária de operações, incluindo operações sobre várias variáveis.

Note-se, no entanto, que a proteção só é efetiva em relação a sequências de instruções que se executem guardadas pelo mesmo mutex. Se alguma thread executar acessos à variável `counter` sem adquirir primeiro o mutex, estaremos de volta aos *data races*.

O programa deverá apresentar o valor esperado de 10 000 000 e a mensagem `OK`.

### Compilação e execução

```sh
make
./mutex
```

### Sugestões de exploração

- Executar o programa várias vezes e confirmar o valor final do contador.
- Comparar os tempos de execução das versões com variável atómica e com mutex, recorrendo a `time ./atomic` e `time ./mutex` nas respetivas diretorias. Utilizar os mesmos números de incrementos.
- Deslocar a aquisição do mutex para antes do ciclo `for` e a sua libertação para depois do ciclo. Verificar se o resultado continua correto e comparar os tempos de execução. Quantas vezes é adquirido o mutex em cada uma das versões? Que parte do trabalho dos quatro fios de execução passa a ser realizada em exclusão mútua?
