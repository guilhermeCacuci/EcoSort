#include <LiquidCrystal.h>
#include <EEPROM.h>

// Pinos dos componentes e valores usados na calibracao
const int LDR = A0, FSR = A1, POT = A2;
const int BOTAO = 2, TRIG = 3, ECHO = 4;
const int LEDS[] = {5, 6, 7, 8};
const int LED_TEMPO = 9, BUZZER = 10;
const int ADC_MIN = 0, ADC_MAX = 1023;
const int CARGA_ALTA = 85, CARGA_NORMAL = 75;
const int DIST_CHEIO = 10, DIST_NORMAL = 15;
const int TOTAL = 10, ENDERECO_RECORDE = 0;

LiquidCrystal lcd(11, 12, 13, A3, A4, A5);

// Categorias das lixeiras e residuos que aparecem no jogo
const char* categorias[] = {"Papel", "Plastico", "Metal", "Vidro"};
const char* residuos[] = {
  "Folha de caderno", "Caixa de papelao", "Jornal velho",
  "Garrafa PET", "Pote de iogurte", "Saco plastico",
  "Lata de aluminio", "Tampa metalica", "Pote de vidro", "Garrafa de vidro"
};

// Resposta certa de cada residuo (0 = papel, 1 = plastico, 2 = metal, 3 = vidro)
const int respostas[] = {0, 0, 0, 1, 1, 1, 2, 2, 3, 3};

// Variaveis que guardam as informacoes da partida
int ordem[TOTAL], rodada, pontos, vidas, recorde, escolha, atual;
int luz, carga, perto, longe, falhas;
float distancia;

// Estados em que o jogo pode estar
enum Estado { MENU, JOGO, PAUSA, RESULTADO, FIM };
Estado estado = MENU;

bool sobrecarga, cheio, ecoValido, acertou, segundoSom;
bool anterior = HIGH, estavel = HIGH;

// Variaveis usadas para controlar o tempo com millis()
unsigned long inicio, limite, inicioPausa, tBotao, tSensor, tLCD, tSerial;

// ---------- LEITURA E FILTRAGEM ----------

// Faz a media de 10 leituras para evitar valores instaveis
int media(int pino) {
  analogRead(pino);
  long soma = 0;
  for (int i = 0; i < 10; i++) soma += analogRead(pino);
  return soma / 10;
}

// Debounce (pausa estratégica) para evitar que um clique seja contado varias vezes
bool clique(unsigned long agora) {
  bool leitura = digitalRead(BOTAO);
  if (leitura != anterior) {
    anterior = leitura;
    tBotao = agora;
  }
  if (leitura != estavel && agora - tBotao >= 35) {
    estavel = leitura;
    return leitura == LOW;
  }
  return false;
}

// Envia um pulso pelo ultrassonico e calcula a distancia em cm
float medirDistancia() {
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);

  unsigned long pulso = pulseIn(ECHO, HIGH, 30000UL);

  // Se nao receber o pulso de volta, retorna -1
  if (pulso == 0) return -1;

  return pulso * 0.0343 / 2;
}

void lerSensores() {
  // Converte os valores dos sensores para porcentagem
  luz = map(media(LDR), ADC_MIN, ADC_MAX, 0, 100);
  carga = map(media(FSR), ADC_MIN, ADC_MAX, 0, 100);

  // Divide o potenciometro em 4 partes, uma para cada lixeira
  int pot = media(POT);
  while (escolha < 3 && pot >= 256 * (escolha + 1) + 12) escolha++;
  while (escolha > 0 && pot < 256 * escolha - 12) escolha--;

  distancia = medirDistancia();

  // Considera falha no ultrassonico depois de 3 leituras invalidas
  if (distancia < 0) {
    perto = longe = 0;
    if (falhas < 3) falhas++;
    if (falhas == 3) ecoValido = false;
  } else {
    falhas = 0;
    ecoValido = true;
  }

  // Histerese: usa limites diferentes para ativar e desativar o alerta
  // Isso evita que o jogo fique pausando e voltando toda hora
  if (carga >= CARGA_ALTA) sobrecarga = true;
  else if (carga <= CARGA_NORMAL) sobrecarga = false;

  // Confirma se a lixeira esta cheia depois de 3 leituras
  if (distancia >= 0 && distancia <= DIST_CHEIO) {
    longe = 0;
    if (perto < 3) perto++;
    if (perto == 3) cheio = true;
  } else if (distancia >= DIST_NORMAL) {
    perto = 0;
    if (longe < 3) longe++;
    if (longe == 3) cheio = false;
  } else perto = longe = 0;
}

// ---------- INTERFACE DO JOGO ----------

// Mostra uma mensagem em cada linha do LCD
void tela(const char* a, const char* b) {
  char texto[17];

  // Preenche os espacos vazios para nao sobrar texto antigo na tela
  lcd.setCursor(0, 0);
  snprintf(texto, sizeof(texto), "%-16.16s", a);
  lcd.print(texto);

  lcd.setCursor(0, 1);
  snprintf(texto, sizeof(texto), "%-16.16s", b);
  lcd.print(texto);
}

// Acende apenas o LED da lixeira selecionada
void leds(int escolhido) {
  for (int i = 0; i < 4; i++) {
    if (i == escolhido) digitalWrite(LEDS[i], HIGH);
    else digitalWrite(LEDS[i], LOW);
  }
}

// Verifica se existe algum problema que precisa pausar o jogo
bool alerta() {
  return sobrecarga || cheio || !ecoValido;
}

// Mostra no LCD o motivo da pausa
void mostrarAlerta() {
  if (!ecoValido) tela("Falha no sensor", "Confira o eco");
  else if (sobrecarga) tela("Carga excessiva", "Diminua a forca");
  else tela("Recipiente cheio", "Afaste o objeto");
}

// ---------- REGRAS DO JOGO ----------

// Prepara o residuo e o tempo da proxima rodada
void novaRodada() {
  atual = ordem[rodada - 1];

  // Conforme o jogador avanca, o tempo diminui
  if (rodada <= 3) limite = 20000;
  else if (rodada <= 7) limite = 15000;
  else limite = 10000;

  // Quanto menor a iluminacao, menor o tempo disponivel
  if (luz < 30) limite -= 6000;
  else if (luz < 60) limite -= 3000;

  inicio = millis();
  estado = JOGO;
  tLCD = inicio - 250;
}

// Reinicia os valores para uma nova partida
void iniciarPartida() {
  pontos = 0;
  vidas = 3;
  rodada = 1;

  // Faz com que a ordem dos residuos varie entre as partidas
  randomSeed(micros());
  for (int i = 0; i < TOTAL; i++) ordem[i] = i;

  // Embaralha a ordem sem deixar os residuos se repetirem
  for (int i = TOTAL - 1; i > 0; i--) {
    int j = random(i + 1);
    int aux = ordem[i];
    ordem[i] = ordem[j];
    ordem[j] = aux;
  }

  novaRodada();
}

// Verifica se o jogador acertou, errou ou deixou o tempo acabar
void responder(bool tempoAcabou) {
  acertou = !tempoAcabou && escolha == respostas[atual];
  segundoSom = false;

  // Se acertar, ganha 100 pontos e toca o som de acerto
  if (acertou) {
    pontos += 100;
    tone(BUZZER, 1500, 250);
    tela("ACERTO! +100", categorias[respostas[atual]]);
  } else {
    vidas--;

    // Perde 25 pontos por tempo esgotado ou 50 por erro
    if (tempoAcabou) {
      pontos -= 25;
      tela("TEMPO ESGOTADO", categorias[respostas[atual]]);
    } else {
      pontos -= 50;
      tela("ERRO! -50", categorias[respostas[atual]]);
    }

    // Nao permite que a pontuacao fique negativa
    if (pontos < 0) pontos = 0;

    tone(BUZZER, 250, 350);
  }

  // Mostra a lixeira correta e apaga o LED do tempo
  leds(respostas[atual]);
  analogWrite(LED_TEMPO, 0);

  inicio = millis();
  estado = RESULTADO;
}

// Finaliza a partida e verifica se o jogador bateu o recorde
void finalizar() {
  if (pontos > recorde) {
    recorde = pontos;

    // Salva o recorde na memoria do Arduino
    EEPROM.put(ENDERECO_RECORDE, recorde);
  }

  char texto[17];
  snprintf(texto, sizeof(texto), "Pts:%d Rec:%d", pontos, recorde);

  if (vidas == 0) tela("GAME OVER: Botao", texto);
  else tela("Venceu! Botao", texto);

  leds(-1);
  estado = FIM;
}

// Funcao que controla o jogo durante cada rodada
void jogar(unsigned long agora, bool apertou) {

  // Pausa o jogo caso algum dos sensores detecte um problema
  if (alerta()) {
    inicioPausa = agora;
    estado = PAUSA;
    leds(-1);
    analogWrite(LED_TEMPO, 0);
    mostrarAlerta();
    tone(BUZZER, 350, 200);
    return;
  }

  // Calcula quanto tempo ja passou desde o inicio da rodada
  unsigned long passou = agora - inicio;

  if (passou >= limite) responder(true);
  else if (apertou) responder(false);
  else {
    leds(escolha);

    // O brilho do LED diminui conforme o tempo vai acabando
    analogWrite(LED_TEMPO, map(limite - passou, 0, limite, 0, 255));

    // Atualiza o LCD a cada 250 ms
    if (agora - tLCD >= 250) {
      tLCD = agora;
      char texto[17];

      snprintf(texto, sizeof(texto), "%-8s %2lus OK",
               categorias[escolha], (limite - passou + 999) / 1000);

      tela(residuos[atual], texto);
    }
  }
}

// Controla as mensagens e os sons depois de cada resposta
void feedback(unsigned long agora) {
  unsigned long tempo = agora - inicio;

  // Toca o segundo som de acerto sem precisar usar delay
  if (acertou && !segundoSom && tempo >= 1300) {
    tone(BUZZER, 1500, 350);
    segundoSom = true;
  }

  // Depois de 3,2 segundos, avanca a rodada ou termina o jogo
  if (tempo >= 3200) {
    if (vidas == 0 || rodada == TOTAL) finalizar();
    else {
      rodada++;
      novaRodada();
    }
  } else if (tempo >= 1800 && agora - tLCD >= 250) {
    tLCD = agora;

    // Mostra os pontos e as vidas antes da proxima rodada
    char texto[17];
    snprintf(texto, sizeof(texto), "Pts:%d Vidas:%d", pontos, vidas);

    if (vidas == 0 || rodada == TOTAL) tela(texto, "Fim da partida");
    else tela(texto, "Proxima rodada");
  }
}

// ---------- COMUNICACAO SERIAL ----------

// Envia as informacoes da partida pela porta serial
void enviarStatus() {
  Serial.print(F("Luz: ")); Serial.print(luz);
  Serial.print(F("% Carga: ")); Serial.print(carga);
  Serial.print(F("% Distancia: ")); Serial.print(distancia);
  Serial.println(F(" cm"));

  Serial.print(F("Rodada: ")); Serial.print(rodada);
  Serial.print(F(" Pontos: ")); Serial.print(pontos);
  Serial.print(F(" Vidas: ")); Serial.print(vidas);
  Serial.print(F(" Recorde: ")); Serial.println(recorde);
}

// Recebe os comandos S, R e A pela porta serial
// No Tinkercad usamos o monitor serial no lugar do modulo Bluetooth
void receberComandos() {
  if (Serial.available() > 0) {
    char comando = Serial.read();

    if (comando == 'S' || comando == 's') {
      Serial.println(F("Consulta de status:"));
      enviarStatus();
    } else if (comando == 'R' || comando == 'r') {
      Serial.print(F("Recorde: "));
      Serial.println(recorde);
    } else if (comando == 'A' || comando == 'a') {
      if (alerta()) Serial.println(F("Estacao com alerta"));
      else Serial.println(F("Estacao funcionando normalmente"));
    }
  }
}

// ---------- CONFIGURACAO INICIAL ----------

// Executada uma vez quando o Arduino inicia
void setup() {
  Serial.begin(9600);
  lcd.begin(16, 2);

  // Recupera o recorde salvo na memoria
  EEPROM.get(ENDERECO_RECORDE, recorde);

  // Evita carregar um recorde invalido
  if (recorde < 0 || recorde > 10000) recorde = 0;

  // Define quais pinos sao entradas e quais sao saidas
  pinMode(BOTAO, INPUT_PULLUP);
  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);

  for (int i = 0; i < 4; i++) pinMode(LEDS[i], OUTPUT);

  pinMode(LED_TEMPO, OUTPUT);
  pinMode(BUZZER, OUTPUT);

  tela("ECOSORT", "Botao: iniciar");
}

// ---------- LOOP PRINCIPAL ----------

void loop() {
  unsigned long agora = millis();
  bool apertou = clique(agora);

  // Faz a leitura dos sensores a cada 100 ms
  if (agora - tSensor >= 100) {
    tSensor = agora;
    lerSensores();
  }

  // Recebe os comandos enviados pelo monitor serial
  receberComandos();

  // Envia as informacoes a cada 1 segundo
  if (agora - tSerial >= 1000) {
    tSerial = agora;
    enviarStatus();
  }

  agora = millis();

  // Executa uma acao diferente dependendo do estado do jogo
  switch (estado) {
    case MENU:
      if (apertou) iniciarPartida();
      break;

    case JOGO:
      jogar(agora, apertou);
      break;

    case PAUSA:
      if (!alerta()) {
        // Desconta o tempo da pausa para o jogador nao ser prejudicado
        inicio += agora - inicioPausa;
        estado = JOGO;
      } else if (agora - tLCD >= 250) {
        tLCD = agora;
        mostrarAlerta();
      }
      break;

    case RESULTADO:
      feedback(agora);
      break;

    case FIM:
      // Volta para o menu quando o jogador aperta o botao
      if (apertou) {
        estado = MENU;
        tela("ECOSORT", "Botao: iniciar");
      }
      break;
  }
}