# EcoSort — Desafio da Coleta Seletiva

Projeto Integrador — Trabalho Final (P4)  
Ciência da Computação — PUC Minas  
2026

## 1. Sobre o projeto

O EcoSort é um sistema educativo gamificado baseado em Arduino,
desenvolvido para incentivar o aprendizado sobre a classificação
correta dos resíduos recicláveis.

O projeto combina tecnologia, sustentabilidade, sensores e
estratégias de gamificação, proporcionando uma experiência
interativa de educação ambiental.

## 2. Problema identificado

A separação inadequada dos resíduos dificulta a coleta seletiva
e o reaproveitamento dos materiais recicláveis.

O EcoSort busca contribuir para a conscientização ambiental
por meio de desafios educativos e interativos.

## 3. Objetivos de Desenvolvimento Sustentável

O projeto está relacionado à **ODS 12 — Consumo e Produção
Responsáveis**, da Agenda 2030 da ONU.

Sua proposta está associada à meta 12.5, que busca reduzir
a geração de resíduos por meio da prevenção, redução,
reciclagem e reutilização.

## 4. Proposta de produto (MVP)

- **Problema:** falta de conhecimento sobre coleta seletiva.
- **Público-alvo:** estudantes e participantes de atividades
  de educação ambiental.
- **Solução:** estação educativa gamificada baseada em Arduino.
- **Diferencial:** integração entre gamificação, sustentabilidade,
  monitoramento ambiental e comunicação serial bidirecional.

## 5. Funcionalidades

- Classificação de resíduos recicláveis.
- Sistema de pontuação e vidas.
- Três níveis de dificuldade.
- Dez rodadas por partida.
- Embaralhamento dos resíduos sem repetição.
- Armazenamento do recorde na EEPROM.
- Monitoramento da luminosidade.
- Detecção de sobrecarga.
- Detecção de recipiente cheio.
- Pausa automática da partida.
- Feedback visual e sonoro.
- Comunicação serial bidirecional.

## 6. Componentes utilizados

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

## 7. Funcionamento

1. Inicie a partida pressionando o botão.
2. Observe o resíduo apresentado no LCD.
3. Utilize o potenciômetro para selecionar uma categoria.
4. Confirme a resposta pressionando o botão.
5. Acompanhe a pontuação e as vidas restantes.
6. Complete as dez rodadas antes de perder todas as vidas.

### Categorias

| Cor do LED | Categoria |
|---|---|
| Azul | Papel |
| Vermelho | Plástico |
| Amarelo | Metal |
| Verde | Vidro |

O LED branco indica o tempo restante por meio da variação
de intensidade luminosa utilizando PWM.

## 8. Gamificação

| Evento | Pontuação | Vidas |
|---|---:|---:|
| Acerto | +100 | Sem alteração |
| Erro | -50 | -1 |
| Tempo esgotado | -25 | -1 |

A pontuação mínima é zero.

### Níveis de dificuldade

| Nível | Rodadas | Tempo padrão |
|---|---|---|
| Aprendiz Ambiental | 1 a 3 | 20 segundos |
| Agente Ambiental | 4 a 7 | 15 segundos |
| Guardião do Planeta | 8 a 10 | 10 segundos |

O tempo disponível também é influenciado pela luminosidade
detectada pelo fotoresistor no início de cada rodada.

## 9. Firmware

O código foi desenvolvido em C/C++, utilizando as seguintes
técnicas:

- Modularização por funções.
- Média de dez leituras analógicas.
- Debounce de 35 milissegundos.
- Histerese.
- Calibração dos sensores.
- Controle de tempo com millis().
- Máquina de estados.
- Controle de intensidade por PWM.
- Armazenamento de recorde na EEPROM.
- Comunicação serial bidirecional.

## 10. Conectividade

O EcoSort utiliza comunicação serial a 9600 baud para
enviar informações e receber comandos.

| Comando | Função |
|---|---|
| S | Consultar dados da partida e dos sensores |
| R | Consultar o recorde |
| A | Consultar os alertas da estação |

A comunicação foi implementada e testada utilizando o Monitor
Serial do Tinkercad.

O firmware está preparado para uma futura integração com
um módulo Bluetooth. Entretanto, devido às limitações do
ambiente virtual, não foi estabelecida uma conexão Bluetooth
real com dispositivos móveis.

## 11. Protótipo

O protótipo foi desenvolvido e validado em ambiente virtual
utilizando o Tinkercad.

### Esquemático

![Esquemático do EcoSort](hardware/Esquematico.png)

### Demonstração do circuito

![Circuito do EcoSort](media/Circuito.png)

### Partida em andamento

![Demonstração](media/Demonstracao.png)

### Comunicação serial

![Monitor Serial](media/Monitor_Serial.png)

## 12. Documentação

- [Relatório final](docs/Relatorio_Final.pdf)
- [Algoritmo e pseudocódigo](docs/Algoritmo.pdf)
- [Apresentação](docs/Apresentacao.pdf)
- [Código-fonte](src/EcoSort.ino)

## 13. Links do projeto

- [Projeto no Tinkercad](INSERIR_LINK_TINKERCAD)
- [Vídeo de pitch](INSERIR_LINK_PITCH)
- [Vídeo de demonstração](INSERIR_LINK_DEMONSTRACAO)

## 14. Melhorias futuras

- Construção do protótipo físico.
- Integração com Bluetooth.
- Desenvolvimento de uma interface mobile.
- Ampliação dos desafios educativos.
- Implementação de ranking entre jogadores.

## 15. Integrantes

- Davi Enrique de Matos Rezende
- Davi Rodrigues Barbosa
- Guilherme Caçuci Ladislau
- Keven William

## 16. Tecnologias utilizadas

- Arduino Uno R3
- C/C++
- Tinkercad
- GitHub

---

**EcoSort — Aprender hoje para descartar melhor amanhã.**