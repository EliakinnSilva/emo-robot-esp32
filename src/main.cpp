/*
 * EMO Robot - robô de mesa com ESP32
 * Autor: Eliakinn Enoque
 *
 * Olhos animados no OLED, cabeça que se mexe (pan/tilt), LEDs RGB,
 * sensor de toque, buzzer e sons pelo DFPlayer Mini.
 * Esquema de ligação completo em docs/ligacoes.md
 */

#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Adafruit_NeoPixel.h>
#include <ESP32Servo.h>
#include <DFRobotDFPlayerMini.h>

// ---------- Pinos (ver docs/ligacoes.md) ----------
constexpr uint8_t PIN_OLED_SDA = 21;
constexpr uint8_t PIN_OLED_SCL = 22;
constexpr uint8_t PIN_SERVO_PAN = 13;   // gira a cabeça (esquerda/direita)
constexpr uint8_t PIN_SERVO_TILT = 14;  // inclina a cabeça (cima/baixo)
constexpr uint8_t PIN_LEDS = 18;        // WS2812B (olhos/bochechas)
constexpr uint8_t NUM_LEDS = 4;
constexpr uint8_t PIN_TOQUE = 27;       // TTP223 (carinho na cabeça)
constexpr uint8_t PIN_BUZZER = 25;
constexpr uint8_t PIN_DF_RX = 16;       // ESP32 RX  <- DFPlayer TX
constexpr uint8_t PIN_DF_TX = 17;       // ESP32 TX  -> DFPlayer RX (resistor 1k)
constexpr uint8_t PIN_BATERIA = 34;     // ADC, divisor de tensão da bateria

Adafruit_SSD1306 display(128, 64, &Wire, -1);
Adafruit_NeoPixel leds(NUM_LEDS, PIN_LEDS, NEO_GRB + NEO_KHZ800);
Servo servoPan;
Servo servoTilt;
DFRobotDFPlayerMini dfplayer;
HardwareSerial dfSerial(2);

enum Humor { NEUTRO, FELIZ, SONOLENTO };
Humor humor = NEUTRO;

int olharX = 0;          // deslocamento do olhar (-10..10)
int olharY = 0;
bool olhosAbertos = true;
unsigned long ultimoPiscar = 0;
unsigned long ultimaAcao = 0;
unsigned long felizAte = 0;

// ---------- Olhos no OLED ----------
void desenharOlhos() {
  display.clearDisplay();
  const int cy = 30 + olharY;
  const int esq = 38 + olharX;
  const int dir = 90 + olharX;

  if (!olhosAbertos) {
    // olhos fechados (piscando ou dormindo)
    display.drawLine(esq - 14, cy, esq + 14, cy, SSD1306_WHITE);
    display.drawLine(dir - 14, cy, dir + 14, cy, SSD1306_WHITE);
  } else if (humor == FELIZ) {
    // olhos em arco, sorrindo: ^ ^
    display.drawCircleHelper(esq, cy + 6, 14, 0x3, SSD1306_WHITE);
    display.drawCircleHelper(dir, cy + 6, 14, 0x3, SSD1306_WHITE);
  } else {
    display.fillRoundRect(esq - 13, cy - 16, 26, 32, 9, SSD1306_WHITE);
    display.fillRoundRect(dir - 13, cy - 16, 26, 32, 9, SSD1306_WHITE);
  }

  // boquinha
  if (humor == FELIZ) {
    display.drawCircleHelper(64, 48, 8, 0xC, SSD1306_WHITE);
  } else {
    display.drawLine(58, 54, 70, 54, SSD1306_WHITE);
  }
  display.display();
}

// ---------- LEDs conforme o humor ----------
void atualizarLeds() {
  uint32_t cor;
  switch (humor) {
    case FELIZ:    cor = leds.Color(0, 200, 80);   break;  // verde
    case SONOLENTO: cor = leds.Color(40, 0, 80);   break;  // roxo fraco
    default:       cor = leds.Color(0, 120, 200);  break;  // azul
  }
  for (int i = 0; i < NUM_LEDS; i++) leds.setPixelColor(i, cor);
  leds.show();
}

// ---------- Sons ----------
void bip(int freq, int durMs) {
  ledcWriteTone(2, freq);
  delay(durMs);
  ledcWriteTone(2, 0);
}

void somFeliz() {
  bip(880, 90);
  bip(1175, 90);
  bip(1568, 140);
  dfplayer.play(1);  // 0001.mp3 no cartão microSD (opcional)
}

// ---------- Cabeça ----------
void moverCabeca(int pan, int tilt) {
  servoPan.write(constrain(pan, 45, 135));
  servoTilt.write(constrain(tilt, 60, 120));
}

void olharAoRedor() {
  olharX = random(-10, 11);
  olharY = random(-4, 5);
  moverCabeca(90 + olharX * 2, 90 + olharY * 2);
  desenharOlhos();
}

// ---------- Bateria (0-100%, aproximado) ----------
int nivelBateria() {
  int leitura = analogRead(PIN_BATERIA);
  float tensao = (leitura / 4095.0f) * 3.3f * 2.0f;  // divisor 100k/100k
  return constrain(map(tensao * 100, 330, 420, 0, 100), 0, 100);
}

void setup() {
  Serial.begin(115200);
  randomSeed(esp_random());

  Wire.begin(PIN_OLED_SDA, PIN_OLED_SCL);
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED não encontrado (confira SDA/SCL e o endereço 0x3C)");
  }

  leds.begin();
  leds.setBrightness(60);
  atualizarLeds();

  ESP32PWM::allocateTimer(0);
  ESP32PWM::allocateTimer(1);
  servoPan.setPeriodHertz(50);
  servoTilt.setPeriodHertz(50);
  servoPan.attach(PIN_SERVO_PAN, 500, 2400);
  servoTilt.attach(PIN_SERVO_TILT, 500, 2400);
  moverCabeca(90, 90);

  pinMode(PIN_TOQUE, INPUT);
  ledcSetup(2, 2000, 10);
  ledcAttachPin(PIN_BUZZER, 2);

  dfSerial.begin(9600, SERIAL_8N1, PIN_DF_RX, PIN_DF_TX);
  if (dfplayer.begin(dfSerial)) {
    dfplayer.volume(18);
    Serial.println("DFPlayer pronto");
  } else {
    Serial.println("DFPlayer não encontrado (sons ficam só no buzzer)");
  }

  desenharOlhos();
  somFeliz();
  Serial.printf("EMO acordou. Bateria: %d%%\n", nivelBateria());
}

void loop() {
  unsigned long agora = millis();

  // Carinho na cabeça: fica feliz por 3 segundos
  if (digitalRead(PIN_TOQUE) == HIGH && humor != FELIZ) {
    humor = FELIZ;
    felizAte = agora + 3000;
    atualizarLeds();
    desenharOlhos();
    somFeliz();
    moverCabeca(90, 75);  // inclina a cabeça para o carinho
  }
  if (humor == FELIZ && agora > felizAte) {
    humor = NEUTRO;
    atualizarLeds();
    moverCabeca(90, 90);
    desenharOlhos();
  }

  // Piscar a cada 2,5-5 s
  if (agora - ultimoPiscar > (unsigned long)random(2500, 5000)) {
    ultimoPiscar = agora;
    olhosAbertos = false;
    desenharOlhos();
    delay(140);
    olhosAbertos = true;
    desenharOlhos();
  }

  // Olhar ao redor a cada 4-8 s (quando não está recebendo carinho)
  if (humor == NEUTRO && agora - ultimaAcao > (unsigned long)random(4000, 8000)) {
    ultimaAcao = agora;
    olharAoRedor();
  }

  delay(30);
}
