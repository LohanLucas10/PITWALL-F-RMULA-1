# PitWall

Uma corrida de Fórmula 1 de 30 voltas que roda inteira no terminal, escrita em C puro, sem nenhuma biblioteca além da padrão. São oito pilotos gastando pneu e combustível, e do lado um engenheiro automático que vai dizendo quem deveria parar no box e por quê.

<img src="img/corrida.webp" width="100%" alt="O painel no terminal durante uma corrida: posição, diferença para o líder, velocidade, pneu, combustível, temperatura e os avisos da equipe.">

Dá para rodar sem baixar nada, num terminal que eu coloquei [no meu site](https://lohanlucas10.github.io/Portifolio/#pitwall). É este mesmo código, compilado para WebAssembly sem mudar uma linha.

> **In English:** a 30-lap Formula 1 race that runs in the terminal, written in C11 with only the standard library. It simulates tyre wear, fuel, engine temperature, overtakes and pit stops for eight drivers, plus a rule-based strategist that scores the pit window. Runs can be reproduced with a seed, and CI builds and tests it on Linux, macOS and Windows.

## Como rodar

```bash
make
./pitwall
```

No Windows com MinGW é `mingw32-make`. A corrida leva uns dois minutos, e tudo que acontece nela também fica gravado em `logs/race_log.txt`.

```bash
./pitwall --rapido                 # vai direto para o resultado
./pitwall --semente 42             # repete sempre a mesma corrida
./pitwall --voltas 10 --semente 7  # dá para combinar
make test                          # roda os testes
```

## Como funciona

A cada passo da simulação a corrida anda uns 18 segundos de pista. Primeiro cada carro atualiza velocidade, pneu, combustível e temperatura, depois as posições são recalculadas pela distância percorrida, e só então entram os eventos, a estratégia e os alertas.

A decisão de parar no box é uma nota de 0 a 1 que junta quatro coisas: desgaste do pneu (45%), combustível (20%), risco da posição atual (20%) e a distância para o carro da frente (15%). Acima de 0,72 o engenheiro chama para o box. Preferi uma conta assim, com pesos à vista, porque dá para olhar o resultado e entender de onde ele veio.

```text
src/race.c        o passo da corrida, posições e chegada
src/telemetry.c   velocidade, pneu, combustível e temperatura
src/strategy.c    a nota que decide a hora de parar
src/events.c      pit stop, ultrapassagem, incidente
src/alerts.c      percebe quando um carro sai do normal
src/dashboard.c   o painel no terminal
src/logger.c      o registro em arquivo
tests/            testes das regras
```

Se for ler um arquivo só, vai no `strategy.c`.

## Dois erros que valeram a pena

A corrida às vezes não terminava. O líder completava a distância toda, mas a divisão em `float` dava 29,99999 voltas e o arredondamento para baixo deixava ele preso na volta 29 para sempre. Hoje quem fez a distância conta como completo, sem depender da divisão.

O outro era o combustível, que zerava na terceira volta. O consumo é por passo, e cada passo valia menos de um segundo de pista, então uma corrida tinha vinte vezes mais passos do que devia. Os dois casos viraram teste em `tests/test_corrida.c`.

## O que ainda falta

Safety car, chuva mudando o desgaste, e o carro parar de verdade quando acaba o combustível.
