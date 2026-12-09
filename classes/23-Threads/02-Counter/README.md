# ISEL · LEIC
## Programação de Sistemas de Computadores  

### Acesso concorrente a estado partilhado

Este exemplo demonstra os problemas que podem surgir quando vários fios de execução modificam, sem sincronização, uma variável partilhada.

São criadas quatro threads, todas a executar a função `increment`. Cada uma recebe, através do argumento `arg`, o número de incrementos que deve efetuar sobre a variável global `counter`.

A variável é inicializada a zero e declarada `volatile`, para que os acessos não sejam eliminados pelo compilador. Contudo, `volatile` não garante atomicidade nem constitui um mecanismo de sincronização entre fios de execução.

A operação `counter++` envolve, conceptualmente, três passos:

1. Ler o valor de `counter`.
2. Somar uma unidade ao valor lido.
3. Escrever o novo valor em `counter`.

Se dois fios de execução lerem o mesmo valor antes de qualquer deles escrever o resultado, um dos incrementos poderá perder-se.

Depois de esperar pelo término das quatro threads, através de `pthread_join`, o programa compara o valor obtido (`Actual`) com o valor esperado (`Expected`), que é de 10 000 000.

A existência de acessos concorrentes não sincronizados à variável, incluindo escritas, constitui uma corrida de dados (*data race*). Em C, esta situação tem comportamento indefinido. A perda de incrementos é uma manifestação possível, não um resultado garantido.

### Compilação e execução

```sh
make
./counter
```

### Sugestões de exploração

- Executar o programa várias vezes, sem o alterar. Verificar se o valor final é sempre o mesmo.
- Reduzir substancialmente os números de incrementos em `counts` (por exemplo, para 10, 20, 30 e 40) e repetir a experiência. É possível que o problema deixe de ser visível, mesmo sem ter sido resolvido.
- Aumentar progressivamente esses números e observar quando começam a surgir diferenças entre o valor esperado e o valor obtido.

A apresentação de `OK`, mesmo em várias execuções consecutivas, não demonstra que o programa esteja correto.
