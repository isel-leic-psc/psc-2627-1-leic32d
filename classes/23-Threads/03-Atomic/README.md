# ISEL · LEIC
## Programação de Sistemas de Computadores  

### Operações atómicas sobre estado partilhado

Este exemplo resolve o problema apresentado em `02-Counter`, recorrendo a uma variável de tipo atómico, disponibilizado pela linguagem C.

Mantêm-se as quatro threads e a função `increment`. A diferença essencial está na declaração da variável global:

```c
_Atomic uint64_t counter = 0;
```

A operação `counter++`, aplicada a uma variável de tipo atómico, constitui uma única operação atómica de leitura, modificação e escrita (*read-modify-write*). Os incrementos concorrentes não se perdem.

Ao contrário de `volatile`, o qualificativo `_Atomic` assegura a atomicidade dos acessos à variável e, neste caso, do próprio incremento. Não é necessário utilizar um mutex para proteger esta operação.

Depois de esperar pelo término das quatro threads, o programa deverá apresentar o valor esperado de 10 000 000 e a mensagem `OK`.

### Compilação e execução

```sh
make
./atomic
```

### Sugestões de exploração

- Executar o programa várias vezes, utilizando números de incrementos pequenos e grandes, como no exemplo anterior.
- Substituir `counter++` por `atomic_fetch_add(&counter, 1)`. Verificar que o resultado se mantém correto.
- Comparar os tempos de execução deste programa e do anterior, utilizando `time ./atomic` e `time ./counter`, respetivamente, com os mesmos números de incrementos.
