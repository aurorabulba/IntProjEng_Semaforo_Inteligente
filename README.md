# IntProjEng_Semaforo_Inteligente

Trabalho da disciplina de **Introdução ao Projeto de Engenharia**, da Universidade Federal de Minas Gerais (UFMG).

## 1. Introdução e contextualização

Este documento apresenta a especificação e as diretrizes para o desenvolvimento de um sistema embarcado de controle de **semáforo inteligente**.

O objetivo central é transpor a lógica de controle digital baseada em hardware para um sistema microcontrolado prático, mantendo o rigor no gerenciamento dinâmico do tráfego urbano em um cruzamento simulado entre uma via principal, uma via secundária e uma travessia de pedestres.

## 2. O que é o projeto (What)

O projeto consiste na implementação de um controlador de tráfego inteligente em um cruzamento viário. Diferente dos semáforos convencionais, de ciclos fixos e temporizados estaticamente, o sistema opera de maneira **reativa**, ajustando suas fases com base nas condições reais do tráfego e em solicitações externas.

As entradas do sistema são:

- **Sensor de veículos da via principal:** detecta o fluxo de automóveis na via de maior prioridade.
- **Sensor de veículos da via secundária:** identifica a presença de veículos aguardando para acessar ou cruzar a via principal.
- **Botão de pedestre (botoeira):** dispositivo acionado por pedestres para requisitar a abertura do sinal de travessia segura.

O núcleo de processamento gerencia o acionamento de um conjunto de LEDs de sinalização viária (verde, amarelo e vermelho para cada via), garantindo intervalos de segurança adequados (como o tempo de amarelo e o tempo de vermelho total entre as trocas) para evitar colisões e conflitos no fluxo.

## 3. Por que o projeto é relevante (Why)

A motivação para este projeto fundamenta-se em sua relevância pedagógica e tecnológica:

1. **Aplicação prática de conceitos de sistemas digitais e embarcados:** o projeto funciona como uma ponte entre a teoria de autômatos finitos e a implementação prática em microcontroladores, exigindo planejamento rigoroso da lógica sequencial e do tratamento de entradas assíncronas, como o botão do pedestre.

## 4. Como o sistema funciona (How)

A arquitetura baseia-se em uma abordagem estruturada de software embarcado e eletrônica aplicada.

### 4.1. Lógica de controle e máquina de estados

O comportamento do semáforo é modelado por uma **Máquina de Estados Finitos (FSM)** com seis estados operacionais distintos. A FSM gerencia as transições entre os sinais verdes, amarelos e vermelhos das vias, bem como o ciclo de travessia de pedestres e os intervalos de segurança necessários.

### 4.2. Arquitetura de hardware

- **Unidade de processamento:** microcontrolador Arduino UNO, responsável por executar o código de controle e gerenciar as temporizações via software.
- **Sinalização visual:** LEDs vermelho, amarelo e verde para simular as luzes de tráfego de cada via.
- **Entradas:** sensores ultrassônicos HC-SR04 para a detecção de veículos nas duas vias e um botão (push-button) simulando a botoeira de pedestres.
- **Interface de circuito:** resistores limitadores de corrente e protoboard para a montagem dos componentes.

| Componente | Pino(s) |
|---|---|
| LEDs via principal (vermelho / amarelo / verde) | 13 / 12 / 11 |
| LEDs via secundária (vermelho / amarelo / verde) | 10 / 9 / 8 |
| Sensor 1, via principal (trig / echo) | 7 / 6 |
| Sensor 2, via secundária (trig / echo) | 5 / 4 |
| Botoeira de pedestre | 3 |

### 4.3. Temporização e ciclos

As temporizações de permanência em cada estado são controladas por funções de temporização interna do microcontrolador, garantindo que o sistema atenda aos parâmetros de segurança definidos no projeto lógico original.

| Fase | Duração |
|---|---|
| Verde | 500 ms |
| Amarelo | 200 ms |
| Vermelho total (segurança) | 100 ms |

Um veículo é considerado presente quando o sensor mede uma distância menor que **10 cm**.

## 5. Circuito do Semáforo Inteligente no TinkerCad
![Circuito do semáforo inteligente no Tinkercad](<img width="1536" height="598" alt="semaforo" src="https://github.com/user-attachments/assets/18741faa-8646-4f13-b59e-aee348c7c3a9" />)

[semaforo.pdf](https://github.com/user-attachments/files/35522526/semaforo.pdf)
