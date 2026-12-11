# EcoSort — Desafio da Coleta Seletiva

Trabalho Final (P4) — Projeto Integrador  
Ciência da Computação — PUC Minas  
2026

## 1. Sobre o projeto

O EcoSort é um sistema educativo gamificado baseado em Arduino,
desenvolvido para incentivar o aprendizado sobre a classificação
correta dos resíduos recicláveis.

O projeto combina tecnologia, sustentabilidade, sensores e
gamificação para proporcionar uma experiência interativa de
educação ambiental.

## 2. Problema identificado

A falta de conhecimento sobre a separação correta dos resíduos
dificulta a coleta seletiva e o reaproveitamento de materiais
recicláveis.

O EcoSort busca contribuir para a conscientização ambiental
por meio de desafios educativos.

## 3. Objetivos de Desenvolvimento Sustentável

O projeto está relacionado à ODS 12 — Consumo e Produção
Responsáveis, especialmente à meta 12.5, que busca reduzir
a geração de resíduos por meio da prevenção, redução,
reciclagem e reutilização.

## 4. Proposta de produto (MVP)

- Problema: falta de conhecimento sobre coleta seletiva.
- Público-alvo: estudantes e participantes de atividades
  de educação ambiental.
- Solução: estação educativa gamificada baseada em Arduino.
- Diferencial: integração entre educação ambiental,
  gamificação, sensores e interatividade.

## 5. Componentes utilizados

| Componente | Quantidade | Pino |
|---|---:|---|
| Arduino Uno R3 | 1 | — |
| Protoboard | 1 | — |
| Fotoresistor (LDR) | 1 | A0 |
| Sensor de força (FSR) | 1 | A1 |
| Potenciômetro de seleção | 1 | A2 |
| Botão | 1 | D2 |
| Sensor ultrassônico | 1 | D3 e D4 |
| LED azul | 1 | D5 |
| LED vermelho | 1 | D6 |
| LED amarelo | 1 | D7 |
| LED verde | 1 | D8 |
| LED branco (PWM) | 1 | D9 |
| Buzzer | 1 | D10 |
| LCD 16x2 | 1 | D11, D12, D13, A3, A4 e A5 |
| Potenciômetro de contraste | 1 | V0 do LCD |
| Resistores de 220 Ω | 6 | — |
| Resistores de 10 kΩ | 2 | — |
| Fios de conexão | Diversos | — |

## 6. Funcionamento

O jogador inicia a partida com três vidas e zero pontos.

A cada rodada, um resíduo é apresentado no LCD. O jogador
seleciona a categoria utilizando o potenciômetro e confirma
sua resposta pressionando o botão.

As categorias são representadas pelas seguintes cores:

- Azul: papel.
- Vermelho: plástico.
- Amarelo: metal.
- Verde: vidro.

O LED branco indica o tempo restante da rodada.

A partida termina após dez rodadas ou quando todas as vidas
são perdidas.

### Funcionamento dos sensores

- LDR: influencia a dificuldade conforme a luminosidade.
- FSR: identifica condições de sobrecarga.
- Ultrassônico: simula a detecção de recipiente cheio.

A partida é pausada automaticamente em condições de
sobrecarga, recipiente cheio ou falha no ultrassônico.

## 7. Gamificação

- Pontuação.
- Sistema de vidas.
- Penalidades.
- Níveis de dificuldade.
- Recorde.
- Aleatoriedade dos resíduos.
- Feedback visual e sonoro.

### Pontuação e penalidades

| Evento | Pontuação | Vidas |
|---|---:|---|
| Acerto | +100 | Sem alteração |
| Erro | -50 | -1 vida |
| Tempo esgotado | -25 | -1 vida |

A pontuação mínima é zero.

### Níveis de dificuldade

| Nível | Rodadas | Tempo padrão |
|---|---|---|
| Aprendiz Ambiental | 1 a 3 | 20 segundos |
| Agente Ambiental | 4 a 7 | 15 segundos |
| Guardião do Planeta | 8 a 10 | 10 segundos |

## 8. Firmware

O código foi desenvolvido em C/C++, utilizando as seguintes
técnicas:

- Modularização por funções.
- Média de dez leituras analógicas.
- Debounce.
- Histerese.
- Filtragem e calibração dos sensores.
- Controle de tempo com millis().
- Máquina de estados.
- Controle de intensidade por PWM.
- Armazenamento do recorde na EEPROM.

## 9. Conectividade

O EcoSort utiliza comunicação serial bidirecional,
permitindo o envio de informações e o recebimento
de comandos.

| Comando | Função |
|---|---|
| S | Consultar informações da partida e dos sensores |
| R | Consultar o recorde |
| A | Consultar os alertas da estação |

Devido às limitações do Tinkercad, a comunicação foi
demonstrada pelo Monitor Serial, preparando o firmware
para uma futura integração Bluetooth.

Não foi realizada uma conexão Bluetooth real nesta versão.

## 10. Documentação

O repositório contém:

- Relatório final do projeto.
- Pseudocódigo.
- Slides da apresentação.
- Código-fonte.
- Esquemático eletrônico.
- Registros do funcionamento no Tinkercad.

## 11. Vídeo do projeto

https://youtu.be/xG8g_ccCejA

## Projeto no Tinkercad

Acesse o circuito completo do EcoSort e execute a simulação:

[Analisar e simular o EcoSort no Tinkercad](https://www.tinkercad.com/things/lf3jkJ8hUxJ-ecosort/editel?sharecode=QVTf3o7odFq5_iM0Ew72bPmIuFM12sutrGOLu9g2j3U)

## 12. Resultados

O projeto foi desenvolvido e testado no Tinkercad,
apresentando funcionamento satisfatório dos sensores,
atuadores, estratégias de gamificação e comunicação serial.

## 13. Melhorias futuras

- Construção do protótipo físico.
- Integração com Bluetooth.
- Desenvolvimento de um aplicativo para celular.
- Ampliação dos desafios educativos.
- Implementação de ranking entre jogadores.

## 14. Integrantes

- Davi Enrique de Matos Rezende
- Davi Rodrigues Barbosa
- Guilherme Caçuci Ladislau
- Keven William

## 15. Tecnologias utilizadas

- Arduino Uno R3
- C/C++
- Tinkercad
- GitHub

---

**EcoSort — Aprender hoje para descartar melhor amanhã.**
