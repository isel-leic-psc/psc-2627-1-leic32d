# ISEL · LEIC
## Programação de Sistemas de Computadores  

### Criação e execução de threads

Este exemplo demonstra a existência de vários fios de execução num mesmo processo. O fio de execução inicial, que executa a função `main`, cria duas threads, cada uma com uma função diferente (`thread_a` e `thread_b`).

- `pthread_create` cria uma thread e indica a função que esta deve executar.
- `sleep(1)` suspende o fio de execução que a invoca durante um segundo, sem suspender os restantes.
- `pthread_join` faz esperar o fio de execução que a invoca até que a thread indicada termine.

As mensagens de cada fio de execução aparecem pela ordem definida na sua função, mas a ordem relativa entre as mensagens dos dois fios de execução não está garantida. O programa demora aproximadamente três segundos a executar.

### Compilação e execução

```sh
make
./threads
```

### Sugestões de exploração

- Executar o programa várias vezes e observar a ordem de apresentação das mensagens.
- Alterar os intervalos entre mensagens de uma das funções e observar o efeito.
- Colocar o primeiro `pthread_join` imediatamente a seguir ao primeiro `pthread_create`, antes de criar a segunda thread. Comparar a ordem das mensagens e a duração da execução.
- Retirar os dois `pthread_join` e observar o que acontece quando `main` termina sem esperar pelas threads. O término do processo implica o término de todos os seus fios de execução.
