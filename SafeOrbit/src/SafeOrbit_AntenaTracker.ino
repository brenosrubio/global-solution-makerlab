/*
 * ============================================================
 *  SafeOrbit — Estação Terrestre de Rastreamento de Satélite
 *  Braço Robótico de Antena (Ground Station Antenna Tracker)
 * ============================================================
 *
 * Componentes:
 *   - Arduino Uno
 *   - Servo 1 (Azimute) → pino 9  — rota a antena horizontalmente (0°–180°)
 *   - Servo 2 (Elevação) → pino 10 — inclina a antena verticalmente (0°–180°)
 *   - LED de status       → pino 13 (com resistor 220Ω)
 *
 * Alimentação: Fonte de bancada configurada para 5V ou 6V
 *              (VCC dos servos DIRETO na fonte, GND comum com Arduino)
 *
 * Comandos via Monitor Serial (9600 baud):
 *   U → Aumenta elevação (Up)    +10°
 *   D → Diminui elevação (Down)  -10°
 *   L → Gira antena para esquerda (Left)  -10° azimute
 *   R → Gira antena para direita (Right)  +10° azimute
 *   O → Open / Libera trava (simula abertura do feed da antena)
 *   C → Close / Trava (simula fechamento do feed da antena)
 *   H → Home — retorna ambos servos para posição inicial (90°, 90°)
 *   S → Status — imprime ângulos atuais no Serial
 *
 * LED:
 *   - Ligado fixo  → antena em posição "travada" (Lock)
 *   - Piscando lento (1s) → standby / aguardando sinal
 *   - Piscando rápido (200ms) → executando movimento
 * ============================================================
 */

#include <Servo.h>

// ── Pinos ──────────────────────────────────────────────────
const int PIN_SERVO_AZIMUTE  = 9;
const int PIN_SERVO_ELEVACAO = 10;
const int PIN_LED            = 13;

// ── Objetos ────────────────────────────────────────────────
Servo servoAzimute;
Servo servoElevacao;

// ── Estado atual ───────────────────────────────────────────
int anguloAzimute  = 90;   // posição inicial central
int anguloElevacao = 90;   // posição inicial central
bool antenaAberta  = false; // false = fechada/travada, true = aberta/ativa
bool ledFixo       = false;

// ── Incremento por comando ─────────────────────────────────
const int PASSO = 10;   // graus por comando

// ── Limites dos servos ─────────────────────────────────────
const int ANGULO_MIN = 0;
const int ANGULO_MAX = 180;

// ── Variável de controle do LED piscante ───────────────────
unsigned long ultimoToggleLed = 0;
int intervaloLed = 1000;  // ms

// ===========================================================
void setup() {
  Serial.begin(9600);

  // Anexa servos aos pinos
  servoAzimute.attach(PIN_SERVO_AZIMUTE);
  servoElevacao.attach(PIN_SERVO_ELEVACAO);

  // Posição inicial
  servoAzimute.write(anguloAzimute);
  servoElevacao.write(anguloElevacao);

  // Configura LED
  pinMode(PIN_LED, OUTPUT);
  digitalWrite(PIN_LED, LOW);

  // Mensagem de boas-vindas
  Serial.println(F("============================================"));
  Serial.println(F("  SafeOrbit — Ground Station Antenna Tracker"));
  Serial.println(F("============================================"));
  Serial.println(F("Comandos disponíveis:"));
  Serial.println(F("  U = Elevacao UP    | D = Elevacao DOWN"));
  Serial.println(F("  R = Azimute RIGHT  | L = Azimute LEFT"));
  Serial.println(F("  O = Open (ativar)  | C = Close (travar)"));
  Serial.println(F("  H = Home (90,90)   | S = Status"));
  Serial.println(F("--------------------------------------------"));
  Serial.println(F("Digite um comando e pressione Enter."));
}

// ===========================================================
void loop() {
  // ── Lê comando serial ───────────────────────────────────
  if (Serial.available() > 0) {
    char cmd = (char)Serial.read();
    cmd = toupper(cmd);  // aceita maiúscula e minúscula

    switch (cmd) {

      // ── U: aumenta elevação ──────────────────────────────
      case 'U':
        anguloElevacao = constrain(anguloElevacao + PASSO, ANGULO_MIN, ANGULO_MAX);
        servoElevacao.write(anguloElevacao);
        piscarLedRapido();
        Serial.print(F("↑ Elevação: "));
        Serial.print(anguloElevacao);
        Serial.println(F("°"));
        break;

      // ── D: diminui elevação ──────────────────────────────
      case 'D':
        anguloElevacao = constrain(anguloElevacao - PASSO, ANGULO_MIN, ANGULO_MAX);
        servoElevacao.write(anguloElevacao);
        piscarLedRapido();
        Serial.print(F("↓ Elevação: "));
        Serial.print(anguloElevacao);
        Serial.println(F("°"));
        break;

      // ── R: gira azimute para direita ─────────────────────
      case 'R':
        anguloAzimute = constrain(anguloAzimute + PASSO, ANGULO_MIN, ANGULO_MAX);
        servoAzimute.write(anguloAzimute);
        piscarLedRapido();
        Serial.print(F("→ Azimute: "));
        Serial.print(anguloAzimute);
        Serial.println(F("°"));
        break;

      // ── L: gira azimute para esquerda ────────────────────
      case 'L':
        anguloAzimute = constrain(anguloAzimute - PASSO, ANGULO_MIN, ANGULO_MAX);
        servoAzimute.write(anguloAzimute);
        piscarLedRapido();
        Serial.print(F("← Azimute: "));
        Serial.print(anguloAzimute);
        Serial.println(F("°"));
        break;

      // ── O: abre / ativa sinal da antena ──────────────────
      case 'O':
        antenaAberta = true;
        ledFixo = true;
        digitalWrite(PIN_LED, HIGH);  // LED fixo = lock de sinal
        Serial.println(F("✔ Antena ABERTA — sinal ativo (Lock ON)"));
        break;

      // ── C: fecha / trava a antena ────────────────────────
      case 'C':
        antenaAberta = false;
        ledFixo = false;
        digitalWrite(PIN_LED, LOW);
        intervaloLed = 1000;  // volta ao blink lento de standby
        Serial.println(F("✖ Antena FECHADA — standby"));
        break;

      // ── H: retorna à posição home ────────────────────────
      case 'H':
        anguloAzimute  = 90;
        anguloElevacao = 90;
        servoAzimute.write(anguloAzimute);
        servoElevacao.write(anguloElevacao);
        antenaAberta = false;
        ledFixo = false;
        Serial.println(F("⌂ HOME — Azimute: 90° | Elevação: 90°"));
        break;

      // ── S: imprime status atual ──────────────────────────
      case 'S':
        Serial.println(F("--- STATUS ---"));
        Serial.print(F("Azimute : ")); Serial.print(anguloAzimute);  Serial.println(F("°"));
        Serial.print(F("Elevação: ")); Serial.print(anguloElevacao); Serial.println(F("°"));
        Serial.print(F("Antena  : ")); Serial.println(antenaAberta ? F("ABERTA (Lock)") : F("FECHADA (Standby)"));
        Serial.println(F("--------------"));
        break;

      // ── Ignora newlines e espaços ────────────────────────
      case '\n':
      case '\r':
      case ' ':
        break;

      // ── Comando desconhecido ─────────────────────────────
      default:
        Serial.print(F("? Comando desconhecido: "));
        Serial.println(cmd);
        break;
    }
  }

  // ── Controla LED piscante (standby) ─────────────────────
  if (!ledFixo) {
    unsigned long agora = millis();
    if (agora - ultimoToggleLed >= (unsigned long)intervaloLed) {
      ultimoToggleLed = agora;
      digitalWrite(PIN_LED, !digitalRead(PIN_LED));
    }
  }
}

// ===========================================================
// piscarLedRapido: pisca o LED 3 vezes rápido ao mover servo
// ===========================================================
void piscarLedRapido() {
  if (ledFixo) return;  // se já estiver em lock, não pisca
  for (int i = 0; i < 3; i++) {
    digitalWrite(PIN_LED, HIGH);
    delay(80);
    digitalWrite(PIN_LED, LOW);
    delay(80);
  }
}
