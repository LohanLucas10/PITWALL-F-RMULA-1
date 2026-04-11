# PitWall - Motor de Simulacao de Telemetria F1

> Simulador de telemetria de corrida de Formula 1 em tempo real, feito em C.

**Tagline:** Motor de simulacao de telemetria em tempo real - feito em C, inspirado em sistemas de F1.

**Descricao de 1 linha para LinkedIn:**  
Simulador de telemetria de Formula 1 no terminal, escrito em C, com rastreamento ao vivo de multiplos pilotos, motor de estrategia baseado em regras, deteccao de anomalias e dashboard em tempo real.

## O que faz

O PitWall simula uma corrida de 30 voltas em tempo real com 8 pilotos.  
A cada tick da simulacao, atualiza:

- velocidade (com variacao controlada por setor)
- tempo de volta e melhor volta
- desgaste de pneu por composto
- nivel de combustivel
- temperatura de motor

Tambem executa:

- eventos de corrida (pit stop, ultrapassagem, setor mais rapido, incidente, perda de ritmo, alerta mecanico)
- recomendacoes de estrategia (baseadas em regras)
- alertas de anomalia (termico, perda de ritmo, combustivel baixo, desgaste critico, anomalia de desempenho)

O dashboard de terminal atualiza continuamente e o backend grava eventos/alertas/estrategias em `logs/race_log.txt`.

## Arquitetura

Arquitetura modular e direta em C:

- `driver.*`: estado e inicializacao dos pilotos
- `telemetry.*`: motor de atualizacao por tick
- `race.*`: loop de corrida, progressao, posicoes e gaps
- `events.*`: eventos probabilisticos e efeitos
- `strategy.*`: camada de decisao por regras
- `alerts.*`: deteccao de anomalias por historico curto
- `dashboard.*`: renderizacao ANSI em tempo real
- `logger.*`: escrita de log textual da corrida
- `main.c`: ciclo de vida da aplicacao

## Como compilar

### Windows (MinGW / WinLibs)

```bash
mingw32-make
```

### Linux / macOS

```bash
make
```

## Como executar

### Windows

```bash
./pitwall
```

ou

```bash
./pitwall.exe
```

### Linux / macOS

```bash
./pitwall
```

## Controles

Nao ha controles interativos nesta versao.  
A simulacao roda automaticamente da volta 1 ate a bandeirada final.

## Estrutura do projeto

```text
pitwall/
|-- Makefile
|-- README.md
|-- .vscode/
|   `-- tasks.json
|-- src/
|   |-- main.c
|   |-- race.c / race.h
|   |-- driver.c / driver.h
|   |-- telemetry.c / telemetry.h
|   |-- dashboard.c / dashboard.h
|   |-- events.c / events.h
|   |-- strategy.c / strategy.h
|   |-- alerts.c / alerts.h
|   `-- logger.c / logger.h
`-- logs/
    `-- race_log.txt
```

## Melhorias futuras

- Sistema de clima impactando degradacao de pneus
- Evento de Safety Car com compactacao do pelotao
- Suporte a cores com ncurses
- Exportacao do resultado final em CSV
- Parametros de corrida e pilotos via argumentos de linha de comando
- Modo replay a partir do arquivo de log
